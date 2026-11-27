/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** texture
*/

#include "texture.hpp"


bool Textures::load(const std::string& filePath) {
    if (!texture.loadFromFile(filePath)) {
        std::cerr << "Failed to load texture from " << filePath << std::endl;
        return false;
    }
    std::cout << "Loaded texture from " << filePath << std::endl;
    return true;
}
sf::Texture& Textures::get() {
    return texture;
}