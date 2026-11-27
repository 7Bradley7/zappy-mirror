/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Core
*/

#include "Core.hpp"
#include <iostream>
#include <string>
#include <regex>
#include <arpa/inet.h>
#include <stdexcept>
#include "Communicate.hpp"
#include "HandleCommands.hpp"

Core::Core() : state("main_menu"), start(false) {}

void Core::main_loop(char **argv) {
  Communicate Server;
  int test = 0;
    Menu main_menu(argv[1], argv[2]);
    Game game;
    HandleCommands update(game);
    while (!WindowShouldClose()) {
        if (state == "main_menu") {
            main_menu.handleFullMenu();
            if (main_menu.get_state() == "start") {
            const std::string hostname = main_menu.get_host();
            const std::string portstr = main_menu.get_port();
            int port = std::stoi(portstr);
            try {
                int sockfd = Server.GraphicalClient(hostname, port);
                if (sockfd < 0) {
                    throw std::runtime_error("Failed to connect to server");
                }
                Server.HandleCommunication(sockfd);
                state = "game";
            } catch (const std::runtime_error& e) {
                std::cerr << e.what() << std::endl;
                CloseWindow();
                exit(EXIT_FAILURE);
                }
            } 
        } else if (state == "game") {
            game.game_draw();
          while (Server.hasCommands()) {
                std::string command = Server.getNextCommand();
                std::cout << "Processing command: " << command << std::endl;
                update.processCommand(command, game);
            if (game.state == "end") {
                state = "end";
                break;
                }
            }
        }
    }
    exit(0);
    CloseWindow();
    return;
}
