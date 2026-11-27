/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** VolumeSlider
*/

#ifndef VOLUMESLIDER_HPP_
#define VOLUMESLIDER_HPP_

#include <raylib.h>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>
#include <cmath>

class VolumeSlider {
    public:
    VolumeSlider() : track{0, 0, 0, 0}, color{0, 0, 0, 0}, knobPos{0, 0}, knobRadius(0), knobClicked(false) {}
    VolumeSlider (float x, float y, float width, float height, Color color, float knobRadius) {
        this->track = { x, y, width, height };
        this->color = color;
        this->knobRadius = knobRadius;
        float initialKnobX = track.x + 40;
        this->knobPos = { initialKnobX, track.y + knobRadius / 2};
        this->knobClicked = false;
    }
        ~VolumeSlider() = default;
        Rectangle track;
        Color color;
        float knobRadius;
        Vector2 knobPos;
        bool knobClicked;
};

#endif /* !VOLUMESLIDER_HPP_ */
