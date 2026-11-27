/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Text
*/

#include "Text.hpp"

Textt::Textt() : font(), text(""), position({0, 0}), fontSize(0), color({0, 0, 0, 0}) {

 }

 Textt::Textt(int x, int y, int width, int height, Color color, const char* fontPath, float fontSize, std::string text) {
    this->rect = { (float)x, (float)y, (float)width, (float)height };
    this->color = color;
    this->font = LoadFont(fontPath);
    this->position = { (float)x, (float)y };
    this->fontSize = fontSize;
    this->text = text;

}