/*
** EPITECH PROJECT, 2024
** B-PRO-400-PAR-4-1-report-cheryne.benali
** File description:
** IObject
*/

#ifndef IOBJECT_HPP_
#define IOBJECT_HPP_

#include <string>
#include <SFML/Graphics.hpp>

namespace GUI {

    class IObject {
        public:
            IObject() = default;
            virtual ~IObject() = default;

            virtual sf::Vector2f getPosition() const = 0;
            virtual void setPosition(const sf::Vector2f& position) = 0;

            virtual const sf::Sprite& getSprite() const = 0;
            virtual void setSprite(const sf::Sprite& sprite) = 0;

            virtual const std::string& getStructure() const = 0;
            virtual void setStructure(const std::string& structure) = 0;

            virtual const std::string& getName() const = 0;
            virtual void setName(const std::string& name) = 0;

            virtual const sf::Texture& getTexture() const = 0;
            virtual void setTexture(const sf::Texture& texture) = 0;

            virtual double getDensity() const = 0;
    };

    class AObject : public IObject {
        public:
            AObject();
            virtual ~AObject();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;

        protected:
            sf::Vector2f position;
            sf::Sprite sprite;
            std::string structure;
            std::string name;
            sf::Texture texture;
            double density;
    };

    class Tiles : public AObject {
        public:
            Tiles();
            ~Tiles();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

    /*class Rectangle : public AObject {
        public:
            Rectangle();
            ~Rectangle();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };*/

    class Food : public AObject {
        public:
            Food();
            ~Food();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

    class Linemate : public AObject {
        public:
            Linemate();
            ~Linemate();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

    class Deraumere : public AObject {
        public:
            Deraumere();
            ~Deraumere();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

    class Sibur : public AObject {
        public:
            Sibur();
            ~Sibur();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

    class Mendiane : public AObject {
        public:
            Mendiane();
            ~Mendiane();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

    class Phiras : public AObject {
        public:
            Phiras();
            ~Phiras();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

    class Thystame : public AObject {
        public:
            Thystame();
            ~Thystame();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

    class Font : public AObject {
        public:
            Font();
            ~Font();

            sf::Vector2f getPosition() const override;
            void setPosition(const sf::Vector2f& position) override;

            const sf::Sprite& getSprite() const override;
            void setSprite(const sf::Sprite& sprite) override;

            const std::string& getStructure() const override;
            void setStructure(const std::string& structure) override;

            const std::string& getName() const override;
            void setName(const std::string& name) override;

            const sf::Texture& getTexture() const override;
            void setTexture(const sf::Texture& texture) override;

            double getDensity() const override;
    };

}

#endif /* !IOBJECT_HPP_ */