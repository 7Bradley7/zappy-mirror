/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Sprite
*/

#ifndef SPRITE_HPP_
#define SPRITE_HPP_

#include <raylib.h>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>
#include <cmath>

class Sprite {

    public:
    Sprite(){}
    Sprite(Texture2D tex, Vector2 pos, float scale = 1.0f) 
        : texture(tex), position(pos), scale(scale) {
        // Calculate the source and destination rectangles based on the texture size
        sourceRect = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
        destRect = { position.x, position.y, sourceRect.width * scale, sourceRect.height * scale };
    }

    // Draw function
    void draw() const {
        // Draw the texture using source and destination rectangles
        DrawTexturePro(texture, sourceRect, destRect, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }
        Texture2D texture;
        Vector2 position;
        float scale;
        Rectangle sourceRect;
        Rectangle destRect;

};

#endif /* !SPRITE_HPP_ */
