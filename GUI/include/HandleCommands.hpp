/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** HandleCommands
*/

#ifndef HANDLECOMMANDS_HPP_
    #define HANDLECOMMANDS_HPP_
    #include <iostream>
    #include <regex>
    #include <string>
    #include <map>
    #include <functional>
    #include "Core.hpp"

class HandleCommands {
    public:
        HandleCommands(Game &game);
        ~HandleCommands();
        void processCommand(const std::string& command, Game &game);

    protected:
    private:
        std::vector<std::pair<std::regex, std::function<void(const std::string&, Game &game)>>> _commandHandlers;
        
        std::string commands;
};

#endif /* !HANDLECOMMANDS_HPP_ */
