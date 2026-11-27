/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** texture
*/

#ifndef TEXTURE_HPP_
#define TEXTURE_HPP_

#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>
#include <SFML/Audio.hpp>

class Textures {
public:
    Textures() = default;
    bool load(const std::string& filePath);
    sf::Texture& get();

private:
    sf::Texture texture;
};
#endif /* !TEXTURE_HPP_ */