/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Menu
*/

#ifndef MENU_HPP_
#define MENU_HPP_

#include <raylib.h>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>
#include <cmath>
#include "VolumeSlider.hpp"
#include "Text.hpp"
#include "Button.hpp"

class Menu {
    public:
        Menu(std::string hostname, std::string portStr) : x(530), y(370), state_game("menu") , selectionPoint{ x * 1.0f, y * 1.0f }, mouseActive(false), changement("start") {
        InitWindow(1920, 1080, "Menu");
        SetTargetFPS(60);
        screenHeight = 1920;
        screenWidth = 1080;
        changement = "start";
        loadFullMenu();
        const char *str = "/home/Jade/2eme_année/B-YEP-400-PAR-4-1-zappy-cheryne.benali/venite-adoremus-font/VeniteAdoremusStraight-Yzo6v.ttf";
        textInput = Textt(900, 400, 200, 30, BLACK, str, 40, hostname);
        textInputports = Textt(900, 600, 200, 30, BLACK, str, 40, portStr);
        }
        void loadFullMenu();
        const std::string get_host();
        const std::string get_port();
        std::string get_state();
        void handleFullMenu();
        ~Menu() = default;

    protected:
        char QWERTYToAZERTY(int key);
        void UpdateTextInput(Textt& input);
        void drawFullMenu();
        void DrawTextInput(const Textt& input);
        void draw_menu_princ();
        void handleMenuOptions();
        void handleMenuHost();
        void handleMenuPorts();
        void handleMenuStart();
        void handle_volume();
        void UpdateVolumeSlider(VolumeSlider& slider);
        void DrawVolumeSlider(VolumeSlider slider);
        float CalculateVolume(const VolumeSlider& slider, float minVolume, float maxVolume);
        void load_start_menu();
        void load_button();
        void loadMusic();
        void load_font();
        void load_sprite();
        void load_text();
        void playMusic();
        void UpdateButtonState(Button& button);
        Button& getButton(const std::string& name);
    private:
        std::vector<std::pair<std::string, Font>> all_font;
        std::vector<std::pair<std::string, Sprite>> all_sprite;
        std::vector<std::pair<std::string, Button>> all_button;
        std::vector<std::pair<std::string, Textt>> all_text;
        std::vector<std::pair<std::string, Textt>> option_text;
        VolumeSlider slider1;
        std::string state_game;
        VolumeSlider slider2;
        Textt textInput;
        Textt textInputports;
        Music backgroundMusic;
        int screenHeight;
        int screenWidth;
        Sound menuSelectionEffect, menuAEffect, menuEchapEffect, menuTypingEffect;
        Vector2 selectionPoint;
        int x, y;
        bool mouseActive;
        std::string changement, typedText, typedTextPorts;
};

#endif /* !MENU_HPP_ */
