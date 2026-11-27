/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** rectangle
*/

#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>
#include <SFML/Audio.hpp>

class Rectangle {
    public:
    Rectangle(const sf::Vector2f& size, const sf::Vector2f& position, const sf::Color& color);
    void draw(sf::RenderWindow& window);
    std::string getState() const;
    const sf::RectangleShape& getShapeConst() const;
    sf::RectangleShape& getShape();
     std::string isPointInside(const sf::Vector2i& point);
    sf::Vector2f getPosition() const;
    void setTexture(const sf::Texture *texture);
    void setSelected(bool selected);
    bool getSelected() const;
    void loadTexture(const sf::Texture *texture);
    void drawing(sf::RenderWindow& window);
    void setString(const std::string& str, sf::Font& font);

    private:
    std::string state;
    int have_text;
    bool isSelected;
    sf::RectangleShape rectangle;
    sf::Sprite sprite;
    sf::Sprite arrow;
    sf::Texture *arrowTexture;
    sf::Font font1;
    sf::Text text; 
};
