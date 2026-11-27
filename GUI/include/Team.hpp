/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Team
*/

#ifndef TEAM_HPP_
#define TEAM_HPP_

#include "Button.hpp"
#include "rlgl.h"
#include "raymath.h"
#include "Text.hpp"
#include <cstring> 
#include "raymath.h"
#include <map>

class Player {
    public:
    Player(int player, int x, int y, int o, int lvl, Rect rect) : _player(player), _x(x), _y(y), _orientation(o), _lvl(lvl), _rect(rect)
    {
        this->food = 0;
        this->linemate = 0;
        this->deraumere = 0;
        this->sibur = 0;
        this->mendiane = 0;
        this->phiras = 0;
        this->thystame = 0;
        init();
    }

    void init() {
        int fontSize = 20;
        str_number = + "player " + std::to_string(_player) + " [lvl" + std::to_string(_lvl) + "]:       " + "(" + std::to_string(_x) + ", " + std::to_string(_y) + ")";
        textSize = MeasureTextEx(GetFontDefault(), str_number.c_str(), fontSize, 1);

        inventory = "food: " + std::to_string(food) + "  linemate: " + std::to_string(linemate) + "  deraumere: " + std::to_string(deraumere);
        inventory2 = "sibur " + std::to_string(sibur) + " mendiane: " + std::to_string(mendiane) + " phiras" + std::to_string(phiras);
    }
    void update_lvl() {
         str_number = + "player " + std::to_string(_player) + " [lvl" + std::to_string(_lvl) + "]:       " + "(" + std::to_string(_x) + ", " + std::to_string(_y) + ")";
    }
    void update_pos() {
         str_number = + "player " + std::to_string(_player) + " [lvl" + std::to_string(_lvl) + "]:       " + "(" + std::to_string(_x) + ", " + std::to_string(_y) + ")";
    }
    void update_inventory() {
        inventory = "food: " + std::to_string(food) + "  linemate: " + std::to_string(linemate) + "  deraumere: " + std::to_string(deraumere);
        inventory2 = "sibur " + std::to_string(sibur) + " mendiane: " + std::to_string(mendiane) + " phiras" + std::to_string(phiras);        
    }
    void draw() {
        DrawText(str_number.c_str(), _rect.x + 10, _rect.y, 20, WHITE);
        DrawText(inventory.c_str(), _rect.x + 10, _rect.y + 40, 15, WHITE);
        DrawText(inventory2.c_str(), _rect.x + 10, _rect.y + 57, 15, WHITE);
    }

    int _x;
    int _y;
    int _player;
    int _lvl;
    int _orientation;

    int food;
    int linemate;
    int deraumere;
    int sibur;
    int mendiane;
    int phiras;
    int thystame;
    std::vector<std::pair<std::string, Button>> all_rect;
    Rect _rect;
    std::string str_number;
    std::string inventory;
    std::string inventory2;
    Vector2 textSize;
};


class TeamInformation  {
    public:
    TeamInformation(std::string name) : _name(name) {
        init();
    }
    TeamInformation() {}
    void init() {
        Color transparent = { 0, 0, 0, 0 };
        char* char_ptr = new char[_name.size() + 1];
        std::strcpy(char_ptr, _name.c_str());

        Font buttonFont = LoadFont("/home/Jade/2eme_année/B-YEP-400-PAR-4-1-zappy-cheryne.benali/venite-adoremus-font/VeniteAdoremusStraight-Yzo6v.ttf");
        Button button2(1630, 50, 280, 80, buttonFont ,BLACK, transparent, char_ptr, 20, WHITE);        
        all_rect.push_back({"rect2", button2});
        

        Rect rect1(1632, 129, 279, 100, transparent, WHITE, 1.0f);
        player_rect.push_back(std::make_pair(false, rect1));

        Rect rect2(1632, 230, 279, 100, transparent, WHITE, 1.0f);
        player_rect.push_back(std::make_pair(false, rect2));

        Rect rect3(1632, 331, 279, 100, transparent, WHITE, 1.0f);
        player_rect.push_back(std::make_pair(false, rect3));

        Rect rect5(1632, 432, 279, 100, transparent, WHITE, 1.0f);
        player_rect.push_back(std::make_pair(false, rect5));

        Rect rect6(1632, 533, 279, 100, transparent, WHITE, 1.0f);
        player_rect.push_back(std::make_pair(false, rect6));

        Rect rect7(1632, 634, 279, 100, transparent, WHITE, 1.0f);
        player_rect.push_back(std::make_pair(false, rect7));

        Rect rect8(1632, 735, 279, 100, transparent, WHITE, 1.0f);
        player_rect.push_back(std::make_pair(false, rect8));

         Rect rect9(1632, 836, 279, 100, transparent, WHITE, 1.0f);
        player_rect.push_back(std::make_pair(false, rect9));
       // team_name = Textt(1690, 50, 300, 100, BLACK, "./venite-adoremus-font/VeniteAdoremusStraight-Yzo6v.ttf", 40, _name);
    }
    void draw() {
    for (const auto& pair : all_rect) {
                auto rect = pair.second;
                rect.draw();
        }
        for (const auto& pair : player_rect) {
                pair.second.draw();
        }
         for (auto& pair : all_player) {
                pair.draw();
        }
     //   team_name.draw();
        
    }
      Rect find_freeSpace() {
        for (auto& pair : player_rect) {
            if (!pair.first) {
                pair.first = true; 
                return pair.second;
            }
        }
        return Rect(0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, 0); // Return a default Rect if no free space is found
    }
    void add(int player, int x, int y, int o, int lvl) {
        auto rect = find_freeSpace();
        Player play(player, x, y, o, lvl, rect);
        all_player.push_back(play);
    }

    std::string _name;
    Textt team_name;
    std::vector<std::pair<std::string, Button>> all_rect;
    std::vector<Player> all_player;
    std::vector<std::pair<bool, Rect>> player_rect;

};
#endif /* !TEAM_HPP_ */
