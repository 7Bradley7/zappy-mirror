/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Button
*/

#ifndef BUTTON_HPP_
#define BUTTON_HPP_

#include <raylib.h>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>
#include <cmath>
#include "Sprite.hpp"

class Button {
    public:
        Button() {}
        Button(int x, int y, int width, int height,Font font, Color color, Color focusColor, const char* text, float fontSize, Sprite hover);
        Button(int x, int y, int width, int height,Font font, Color color,float fontSize, Sprite normal, Sprite hover);
        Button(int x, int y, int width, int height,Color color, Color focusColor);
        Button(int x, int y, int width, int height, Font font, Color color, Color focusColor, const char* text, float fontSize, Color textColor);

        void draw();

         void DrawButton() {

            if (have_text == true) {
                Color buttonColor = color;
            if (hovered) {
                buttonColor = focusColor;
                DrawTextureEx(Hover.texture, {rect.x - 50, rect.y + 40} , 0.0f, Hover.scale, WHITE);
            }

            DrawRectangleRec(rect, buttonColor);

            if (pressed) {
                DrawRectangleLinesEx(rect, 4, WHITE);
            } else {
                DrawRectangleLinesEx(rect, 2, color);
            }

            Vector2 textSize = MeasureTextEx(font, text, fontSize, 1);
            Vector2 textPosition = {
                rect.x + (rect.width - textSize.x) / 2,
                rect.y + (rect.height - textSize.y) / 2
            };

            DrawTextEx(font, text, textPosition, fontSize, 1, BLACK);
            } else if (have_sprite == true) {
                Sprite spriteToDraw = normal;
                    if (hovered) {
                    spriteToDraw = Hover;
                }

                    int spriteWidth = spriteToDraw.texture.width * spriteToDraw.scale;
                int spriteHeight = spriteToDraw.texture.height * spriteToDraw.scale;
                
                Vector2 spritePosition = {
                    rect.x + (rect.width - spriteWidth) / 2,
                    rect.y + (rect.height - spriteHeight) / 2
                };
                DrawRectangleRec(rect, color);
                    DrawTextureEx(spriteToDraw.texture, spritePosition, 0.0f, spriteToDraw.scale, WHITE);

                if (pressed) {
                    DrawRectangleLinesEx(rect, 4, WHITE);
                } else {
                    DrawRectangleLinesEx(rect, 2, color);
                }
            } else {
                    DrawRectangleRec(rect, color);
            }
        }

        ~Button() = default;
        Rectangle rect;
        Color color;
        Color focusColor;
        Color textColor;
        bool pressed;
        bool hovered;
        const char* text;
        Font font;
        float fontSize;
        bool have_text;
        bool have_sprite;
        Sprite normal;
        Sprite Hover;
    protected:
    private:
};
class Rect {
public:
    float x, y, width, height;
    Color fillColor;
    Color outlineColor;
    float outlineThickness;

    Rect(float x, float y, float width, float height, Color fillColor, Color outlineColor, float outlineThickness)
        : x(x), y(y), width(width), height(height), fillColor(fillColor), outlineColor(outlineColor), outlineThickness(outlineThickness) {}

    void draw() const {
        // Draw the filled rectangle
        DrawRectangle(x, y, width, height, fillColor);

        // Draw the outline
        DrawRectangleLinesEx({x - outlineThickness, y - outlineThickness, width + 2 * outlineThickness, height + 2 * outlineThickness}, outlineThickness, outlineColor);
    }
};

#endif /* !BUTTON_HPP_ */
