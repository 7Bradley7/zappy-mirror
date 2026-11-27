/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Button
*/

#include "Button.hpp"


Button::Button(int x, int y, int width, int height,Font font, Color color, Color focusColor, const char* text, float fontSize, Sprite hover) {
    this->rect = { x * 1.0f, y * 1.0f, width * 1.0f, height * 1.0f};
    this->color = color;
    this->focusColor = focusColor;
    this->pressed = false;
    this->hovered = false;
    this->Hover = hover;
    this->text = text;
    this->font = font;
    this->fontSize = fontSize;
     this->textColor = BLACK;
    this->have_text = true;
}
Button::Button(int x, int y, int width, int height,Font font, Color color, Color focusColor, const char* text, float fontSize, Color textColor) {
    this->rect = { x * 1.0f, y * 1.0f, width * 1.0f, height * 1.0f};
    this->color = color;
    this->textColor = textColor;
    this->focusColor = focusColor;
    this->pressed = false;
    this->hovered = false;
    this->text = text;
    this->font = font;
    this->fontSize = fontSize;
    this->have_text = true;
    this->have_sprite = false;
}
Button::Button(int x, int y, int width, int height,Font font, Color color,float fontSize, Sprite normal, Sprite hover) {
    this->rect = { x * 1.0f, y * 1.0f, width * 1.0f, height * 1.0f};
    this->color = color;
    this->pressed = false;
    this->hovered = false;
    this->normal = normal;
    this->Hover = hover;
    this->font = font;
    this->fontSize = fontSize;
    this->have_sprite = true;
    this->have_text = false;
}

 Button::Button(int x, int y, int width, int height,Color color, Color focusColor) {
     this->rect = { x * 1.0f, y * 1.0f, width * 1.0f, height * 1.0f};
    this->color = color;
    this->pressed = false;
    this->hovered = false;
    this->have_sprite = false;
    this->have_text = false;
 }

void Button::draw() {
    if (this->have_text) {
        Color buttonColor = this->color;
        if (this->hovered) {
            buttonColor = this->focusColor;
            if (this->have_sprite) {
                DrawTextureEx(this->Hover.texture, {this->rect.x - 50, this->rect.y + 40}, 0.0f, this->Hover.scale, WHITE);
            }
        }

        DrawRectangleRec(this->rect, buttonColor);

        if (this->pressed) {
            DrawRectangleLinesEx(this->rect, 4, WHITE);
        } else {
            DrawRectangleLinesEx(this->rect, 2, this->color);
        }

        Vector2 textSize = MeasureTextEx(this->font, this->text, this->fontSize, 1);
        Vector2 textPosition = {
            this->rect.x + (this->rect.width - textSize.x) / 2,
            this->rect.y + (this->rect.height - textSize.y) / 2
        };
        
        DrawTextEx(this->font, this->text, textPosition, this->fontSize, 1, this->textColor);
    } else if (this->have_sprite) {
        Sprite spriteToDraw = this->normal;
        if (this->hovered) {
            spriteToDraw = this->Hover;
        }

        int spriteWidth = spriteToDraw.texture.width * spriteToDraw.scale;
        int spriteHeight = spriteToDraw.texture.height * spriteToDraw.scale;
        
        Vector2 spritePosition = {
            this->rect.x + (this->rect.width - spriteWidth) / 2,
            this->rect.y + (this->rect.height - spriteHeight) / 2
        };

        DrawRectangleRec(this->rect, this->color);
        DrawTextureEx(spriteToDraw.texture, spritePosition, 0.0f, spriteToDraw.scale, WHITE);

        if (this->pressed) {
            DrawRectangleLinesEx(this->rect, 4, WHITE);
        } else {
            DrawRectangleLinesEx(this->rect, 2, this->color);
        }
    } else {
        DrawRectangleRec(this->rect, this->color);
    }
}
