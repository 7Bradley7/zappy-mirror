/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Game
*/

#ifndef GAME_HPP_
#define GAME_HPP_

#include "Button.hpp"
#include "rlgl.h"
#include "Text.hpp"
#include <cstring>
#include <map>
#include "Menu.hpp"
#include "Cube.hpp"
#include "Team.hpp"
#include <iostream>
#include <map>
#include <raylib.h>
#include <sstream>
#include <string>

class Game {
    public:
        Game();

        ~Game() = default;
        void drawCubeMap(const Camera& camera, float timer);
        bool IsButtonClicked(Button button);
        void handle_button();
        void draw_player();
        void CheckCubeClick(const Camera& camera);
        void handle_map_info();
        void game_draw();
        void add_player(int player, int x, int y, int o, int lvl, std::string name);
        void game_init();
        void update_pos(int player, int x, int y, int o);
        void update_player(int player);
        void add_egg(int player_nb, int id_egg, int x, int y);
        void update_egg(int id_egg);
        void update_inventory(int player, int food, int linemate, int deraumere, int sibur, int mendiane, int phiras, int thystame);
        void update_lvl(int player, int lvl);
        void add_team(std::string& team_name);
        void expulsion(int player_nb);
        void collecting(int player_nb, int id);

        void broadcast(int player, std::string msg);
        void ressource_drop(int player, int id_ressource);
        void incantation(int x, int y, int player);
        void end_incantation(int x, int y);
        int i;
        std::map<std::pair<int, int>, Cube> cubeMap;
        int hit = 0;
        float timer = 0.0f;
        std::map<int, TeamInformation> team;
        std::vector<Rect> player_rect;
        std::string state;
        protected:
        private:
        std::vector<std::pair<std::string, Button>> all_rect;
        Button next;
        Button prec;
        int team_id;
        std::vector<std::pair<std::string, Sprite>> all_sprite;
        Camera camera;
        Vector2 lastMousePosition;
        float mapZoomFactor;
        float backgroundZoomFactor;
        Ray ray = { 0 };
        RayCollision collision = { 0 }; 
        Model model;
};

#endif /* !GAME_HPP_ */
