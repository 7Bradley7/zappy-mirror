/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Text
*/

#ifndef TEXT_HPP_
#define TEXT_HPP_

#include <raylib.h>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>
#include <cmath>

class Textt {
    public:
        Textt();
        Textt(int x, int y, int width, int height, Color color, const char* fontPath, float fontSize, std::string text);
        ~Textt() = default;
        void draw() {
        DrawTextEx(font, text.c_str(), position, fontSize, 1.0f, color);
        }
        void DrawText() const {
            DrawTextEx(font, text.c_str(), position, fontSize, 0, color);
        }
        Font font;
        Rectangle rect;
        std::string text;
        Vector2 position;
        float fontSize;
        Color color;

};

#endif /* !TEXT_HPP_ */
