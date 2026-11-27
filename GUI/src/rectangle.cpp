/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** rectangle
*/

#include "rectangle.hpp"

Rectangle::Rectangle(const sf::Vector2f& size, const sf::Vector2f& position, const sf::Color& color) : state("false") {
    rectangle.setSize(size);
    rectangle.setPosition(position);
    rectangle.setFillColor(color);
    arrow.setScale(3.0f, 3.0f);
    arrow.setPosition((position.x - 45), position.y);
    have_text = false;
}

std::string Rectangle::isPointInside(const sf::Vector2i& point) {
sf::Vector2f floatPoint(point.x, point.y);
if (rectangle.getGlobalBounds().contains(floatPoint)) {
    state = "true";
    rectangle.setFillColor(sf::Color(245, 245, 220));
} else {
    state = "false";
    rectangle.setFillColor(sf::Color::Transparent);
}
return state;
}

void Rectangle::draw(sf::RenderWindow& window) {
    window.draw(rectangle);
    if (have_text) {
        window.draw(text);
    }
}

std::string Rectangle::getState() const {
    return state;
}

const sf::RectangleShape& Rectangle::getShapeConst() const {
    return rectangle;
}

sf::RectangleShape& Rectangle::getShape() {
    return rectangle;
}

sf::Vector2f Rectangle::getPosition() const {
    return rectangle.getPosition();
}

void Rectangle::setTexture(const sf::Texture *texture) {
    sprite.setTexture(*texture);
    sf::FloatRect rectBounds = rectangle.getGlobalBounds();
    sprite.setPosition(rectBounds.left, rectBounds.top);
    sprite.setScale(rectBounds.width / sprite.getGlobalBounds().width, 
                    rectBounds.height / sprite.getGlobalBounds().height);
}

void Rectangle::setSelected(bool selected) {
    isSelected = selected;
    if (isSelected) {
        rectangle.setOutlineColor(sf::Color::White);
        rectangle.setOutlineThickness(5.f);
    } else {
        rectangle.setOutlineColor(sf::Color::Transparent);
        rectangle.setOutlineThickness(0.f);
    }
}

bool Rectangle::getSelected() const {
    return isSelected;
}
    void Rectangle::loadTexture(const sf::Texture *texture) {
    arrow.setTexture(*texture);
}

void Rectangle::drawing(sf::RenderWindow& window) {
    if (state == "true") {
        window.draw(arrow);
    }
}

void Rectangle::setString(const std::string& str, sf::Font& font) {
    if (!font.getInfo().family.empty()) {
        text.setFont(font);
        text.setCharacterSize(50);
        text.setFillColor(sf::Color::Black);
        text.setString(str);
        sf::FloatRect textBounds = text.getLocalBounds();
        sf::FloatRect rectBounds = rectangle.getGlobalBounds();
        text.setPosition(
            rectBounds.left + (rectBounds.width - textBounds.width) / 2.0f,
            rectBounds.top + (rectBounds.height - textBounds.height) / 2.0f - textBounds.top
        );
        have_text = true;
    } else {
        std::cerr << "Font not loaded properly\n";
    }
}
