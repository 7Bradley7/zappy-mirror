/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Cube
*/

#include "Button.hpp"
#include "Encapsulation.hpp"
#include "rlgl.h"
#include "Text.hpp"
#include <cstring> 
#include <map>
#include <algorithm>

struct Particle {
    Vector2 position;
    Vector2 velocity;
    float radius;
    Color color;
    float lifeTime;
    Texture2D sprite;

     Particle(Vector2 pos, Vector2 vel, float rad, Color col, float life, Texture2D tex)
        : position(pos), velocity(vel), radius(rad), color(col), lifeTime(life), sprite(tex) {}

};

class Cube {
    public:
     Cube(Texture2D top, Texture2D bottom, Texture2D front, Texture2D back, Texture2D left, Texture2D right, Vector3 position, float width, float height, float length);
    ~Cube();
    Cube();

    void SetSpriteInCell(int cellIndex, const std::string& identifier, const Sprite& sprite);

    void DrawSprites(const Camera& camera) const;
    void set_collect(bool state);
    void DrawSprite(const Sprite& sprite, const Vector3& position, const Camera& camera) const;
    int FindFreeSpaceInGrid() const;
    void start_incantation();
    void add_content(std::string name);
    void erase_sprite(std::string str);
    int check_sprite(std::string str);
    void contentOfTiles(int food, int linemate, int deraumere, int sibur, int mendiane, int phiras, int thystame);
    void CalculateTopFaceGrid();
    void draw_player(float playerWidth, float playerHeight, float playerLength, const Quaternion& orientation, float x, float y, float z);
    void Draw(const Camera& camera);
    void dropping(int id_ressources);
    void SetSelected(bool selected);
    bool CheckCollisionPointBox(Vector3 point, BoundingBox box) const;
    bool IsMouseOver(const Vector3& mouseWorldPos) const;
    void EraseSpriteByString(const std::string& identifier);
    int CountSprites(std::string str) const;
    void init_effect();
    void update_effect(const std::string& key);
    void set_broadcast(std::string str);

    Font customFont;
    Vector3 position2;
    float timer;
    bool isSelected;
    bool set_incantation;
    int _food;
    int _linemate;
    int _deraumere;
    int _sibur;
    int _mendiane;
    int _phiras;
    int _thystame;
    bool drop;
    float rotation = 0.0f;
    Sprite Sprite_drop;
    std::string broadcast;
    std::vector<int> egg;
    RenderTexture2D target;
    Sprite effect;
    Sprite Sprite_food;
    Sprite incantation;
    Sprite Sprite_linemate;
    Sprite Sprite_deraumere;
    Sprite Sprite_sibur;
    Sprite Sprite_mendiane;
    Sprite Sprite_phiras;
    Sprite Sprite_thystame;
    Sprite Sprite_egg;
    Texture2D topTexture;
    Texture2D bottomTexture;
    Texture2D frontTexture;
    Texture2D backTexture;
    Texture2D leftTexture;
    Texture2D rightTexture;
    Vector3 position;
    float width, height, length;
    std::vector<Vector3> topFaceGrid;
    std::map<int, std::pair<std::string, Sprite>> cellSprites;
    bool collect;
    int animCount;
    ModelAnimation *animations;
    int currentAnim;
    bool animRunning;
    std::map<std::string, Sprite> particlesMap;
    Model model;
};