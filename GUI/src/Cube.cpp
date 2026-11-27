/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Cube
*/

#include "Cube.hpp"

Cube::Cube(Texture2D top, Texture2D bottom, Texture2D front, Texture2D back, Texture2D left, Texture2D right, Vector3 position, float width, float height, float length) 
: topTexture(top), bottomTexture(bottom), frontTexture(front), backTexture(back), leftTexture(left), rightTexture(right),
    position(position), width(width), height(height), length(length) {
    CalculateTopFaceGrid();
    Sprite_linemate.texture = LoadTexture("./ressources/png/Iron Mineral.png");
    Sprite_linemate.scale = 0.5f;
    Sprite_food.texture = LoadTexture("./ressources/png/22.png");
    Sprite_food.scale = 0.3f;
    Sprite_deraumere.texture = LoadTexture("./ressources/png/Emerald Mineral.png");
    Sprite_deraumere.scale = 0.5f;
    Sprite_sibur.texture = LoadTexture("./ressources/png/Purple Mineral.png");
    Sprite_sibur.scale = 0.5f;
    Sprite_mendiane.texture = LoadTexture("./ressources/png/Copper Mineral.png");
    Sprite_mendiane.scale = 0.5f;
    Sprite_phiras.texture = LoadTexture("./ressources/png/8.png");
    Sprite_phiras.scale = 0.3f;
    Sprite_thystame.texture = LoadTexture("./ressources/png/11.png");
    Sprite_thystame.scale = 0.3f;
    Sprite_egg.texture = LoadTexture("./ressources/png/18.png");
    Sprite_egg.scale = 0.3f;
    this->isSelected = false;
    _food = 0;
    _linemate = 0;
    _deraumere = 0;
    _sibur = 0;
    _mendiane = 0;
    _phiras = 0;
    _thystame = 0;
    broadcast = " ";
    init_effect();
    customFont = LoadFont("./ressources/font/VeniteAdoremusStraight-Yzo6v.ttf");
    animRunning = true;
    incantation.texture = LoadTexture("./ressources/png/Rune2.png");
    const Vector3& position2 = topFaceGrid[4];
    incantation.position.x = position2.x;
    incantation.position.y = position2.y;
    incantation.scale = 1.2f;
    this->position2 = topFaceGrid[4];
    this->position2.y += 0.5f;
    timer = 0.0f;
    this->model = LoadModel("./minecraft_-_steve/scene.gltf");
    }

    Cube::~Cube() {}
    Cube::Cube() = default;

    void Cube::SetSpriteInCell(int cellIndex, const std::string& identifier, const Sprite& sprite) {
    if (cellIndex >= 0 && cellIndex < topFaceGrid.size()) {
        cellSprites[cellIndex] = std::make_pair(identifier, sprite);
    }
}

    void Cube::DrawSprites(const Camera& camera) const {
    for (const auto& cellSpritePair : cellSprites) {
        int cellIndex = cellSpritePair.first;
        const auto& spritePair = cellSpritePair.second;
        const Sprite& sprite = spritePair.second;
        const Vector3& position = topFaceGrid[cellIndex];
        DrawSprite(sprite, position, camera);
        }
    }
    void Cube::set_collect(bool state)
    {
        collect = state;
        std::cout << "collect " << collect << std::endl; 
    }

    void Cube::DrawSprite(const Sprite& sprite, const Vector3& position, const Camera& camera) const {
    Color transparent = { 0, 0, 0, 0 };
    Vector3 adjustedPosition = position;
    adjustedPosition.y += 0.2f;
    DrawBillboard(camera, sprite.texture, adjustedPosition, sprite.scale, WHITE);
}

 int Cube::FindFreeSpaceInGrid() const {
    for (int i = 0; i < 10; ++i) {
        if (i == 4) {
            continue;
        }
        if (cellSprites.find(i) == cellSprites.end()) {
            return i;
        }
    }
    return -1;
}

void Cube::start_incantation() {
    set_incantation = true;
}

void Cube::add_content(std::string name) {
    if (name == "food") {
    int index = FindFreeSpaceInGrid();
    SetSpriteInCell(index, "food", Sprite_food);
    }
    if (name == "linemate") {
    int index = FindFreeSpaceInGrid();
    SetSpriteInCell(index, "linemate", Sprite_linemate);
    }
     if (name == "deraumere") {
    int index = FindFreeSpaceInGrid();
    SetSpriteInCell(index, "deraumere", Sprite_deraumere);
    }
    if (name == "sibur") {
    int index = FindFreeSpaceInGrid();
    SetSpriteInCell(index, "sibur", Sprite_sibur);
    }
     if (name == "mendiane") {
    int index = FindFreeSpaceInGrid();
    SetSpriteInCell(index, "mendiane", Sprite_mendiane);
    }
     if (name == "phiras") {
    int index = FindFreeSpaceInGrid();
    SetSpriteInCell(index, "phiras", Sprite_phiras);
    }
     if (name == "thystame") {
    int index = FindFreeSpaceInGrid();
    SetSpriteInCell(index, " thystame", Sprite_thystame);
    }
      if (name == "egg") {
    int index = FindFreeSpaceInGrid();
    SetSpriteInCell(index, "egg", Sprite_egg);
    }
}

void Cube::erase_sprite(std::string str) {
    for (auto it = cellSprites.begin(); it != cellSprites.end(); ) {
        if (it->second.first == str) {
            it = cellSprites.erase(it);
        } else {
            ++it;
        }
    }
}
int Cube::check_sprite(std::string str) {
     for (const auto& cell: cellSprites) {
            if (cell.second.first == str) {
                return 1;
            }
        }
        return 0;
}

  void Cube::contentOfTiles(int food, int linemate, int deraumere, int sibur, int mendiane, int phiras, int thystame) {
        int check = 0;
        if (food == 0 && _food != 0) {
            erase_sprite("food");
        } else if (food > 0) {
        if (check_sprite("food") == 0) {
            add_content("food");
        }
        }
        _food = food;


        if (linemate == 0 && _linemate != 0) {
            erase_sprite("food");
        } else if (linemate > 0) {
        if (check_sprite("linemate") == 0) {
            add_content("linemate");
        }
        }
        _linemate = linemate;
        
        if (deraumere == 0 && _deraumere != 0) {
            erase_sprite("food");
        } else if (deraumere > 0) {
        if (check_sprite("deraumere") == 0) {
            add_content("deraumere");
        }
        }
        _deraumere = deraumere;

        if (sibur == 0 && _sibur != 0) {
            erase_sprite("sibur");
        } else if (sibur > 0) {
        if (check_sprite("sibur") == 0) {
            add_content("sibur");
        }
        }
        _sibur = sibur;

        if ( mendiane == 0 && _mendiane != 0) {
            erase_sprite("mendiane");
        } else if ( mendiane > 0) {
        if (check_sprite("mendiane") == 0) {
            add_content("mendiane");
        }
        }
        _mendiane = mendiane;

        if (phiras == 0 && _phiras != 0) {
            erase_sprite("phiras");
        } else if (phiras > 0) {
        if (check_sprite("phiras") == 0) {
            add_content("phiras");
        }
        }
        _phiras = phiras;

         if (thystame == 0 && _thystame != 0) {
            erase_sprite("thystame");
        } else if (thystame > 0) {
        if (check_sprite("thystame") == 0) {
            add_content("thystame");
        }
        }
        _thystame = thystame;
        if (collect == true) {
            collect = false;
        }
}
  void Cube::CalculateTopFaceGrid() {
    float cellWidth = width / 3.0f;
    float cellLength = length / 3.0f;
    float x = position.x;
    float y = position.y + height / 2;
    float z = position.z;

    topFaceGrid.clear();
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            Vector3 cellPosition = {x - width / 2 + col * cellWidth + cellWidth / 2, y, z - length / 2 + row * cellLength + cellLength / 2};
            topFaceGrid.push_back(cellPosition);
        }
    }

    std::cout << "Top face grid initialized with " << topFaceGrid.size() << " cells." << std::endl;
}

void Cube::draw_player(float playerWidth, float playerHeight, float playerLength, const Quaternion& orientation, float x, float y, float z) {
    const Vector3& position = topFaceGrid[4];
    Matrix transformMatrix = QuaternionToMatrix(orientation);
    Matrix scaleMatrix = MatrixScale(playerWidth, playerHeight, playerLength);
    Matrix modelWorldMatrix = MatrixMultiply(scaleMatrix, transformMatrix);
    Vector3 adjustedPosition = position;
    adjustedPosition.y += 0.3f;
    model.transform = modelWorldMatrix;

    DrawModel(model, adjustedPosition, 1.0f, WHITE);

}

   void Cube::Draw(const Camera& camera) {
    const float duration = 8.0f;
    const float durations = 5.0f;
        float x = position.x;
        float y = position.y;
        float z = position.z;
        
        rlSetTexture(frontTexture.id);
        rlBegin(RL_QUADS);
        rlNormal3f(0.0f, 0.0f, 1.0f);  rlTexCoord2f(0.0f, 0.0f); rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
        rlTexCoord2f(1.0f, 0.0f); rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
        rlTexCoord2f(1.0f, 1.0f); rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
        rlTexCoord2f(0.0f, 1.0f); rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
        rlEnd();
        rlSetTexture(0);

        rlSetTexture(topTexture.id);
        rlBegin(RL_QUADS);
        rlNormal3f(0.0f, 1.0f, 0.0f);
        rlTexCoord2f(0.0f, 1.0f); rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
        rlTexCoord2f(1.0f, 0.0f); rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
        rlTexCoord2f(1.0f, 1.0f); rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
        rlEnd();
        rlSetTexture(0);

        rlSetTexture(backTexture.id);
        rlBegin(RL_QUADS);
        rlNormal3f(0.0f, 0.0f, -1.0f);
        rlTexCoord2f(1.0f, 0.0f); rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
        rlTexCoord2f(1.0f, 1.0f); rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
        rlTexCoord2f(0.0f, 1.0f); rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
        rlEnd();
        rlSetTexture(0);

        rlSetTexture(bottomTexture.id);
        rlBegin(RL_QUADS);
        rlNormal3f(0.0f, -1.0f, 0.0f);
        rlTexCoord2f(1.0f, 1.0f); rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
        rlTexCoord2f(0.0f, 1.0f); rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
        rlTexCoord2f(1.0f, 0.0f); rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
        rlEnd();
        rlSetTexture(0);

        rlSetTexture(rightTexture.id);
        rlBegin(RL_QUADS);
        rlNormal3f(1.0f, 0.0f, 0.0f);
        rlTexCoord2f(1.0f, 0.0f); rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
        rlTexCoord2f(1.0f, 1.0f); rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
        rlTexCoord2f(0.0f, 1.0f); rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
        rlEnd();
        rlSetTexture(0);

        rlSetTexture(leftTexture.id);
        rlBegin(RL_QUADS);
        rlNormal3f(-1.0f, 0.0f, 0.0f);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
        rlTexCoord2f(1.0f, 0.0f); rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
        rlTexCoord2f(1.0f, 1.0f); rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
        rlTexCoord2f(0.0f, 1.0f); rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
        rlEnd();
        rlSetTexture(0);
        
        if (isSelected == true) {
            DrawCubeWires(position, width + 0.2f, height + 0.2f, length + 0.2f, WHITE);
        }
        DrawSprites(camera);

        if (timer < duration) {
        const Vector3& position = topFaceGrid[4];
        Vector3 adjustedPosition = position;
        adjustedPosition.y += 1.8f;
        DrawBillboard(camera, effect.texture, adjustedPosition, effect.scale + 2.0f, WHITE);
        }
        if (timer < durations && broadcast != " ") {
        Color transparent = { 0, 0, 0, 0 };
        Color lightGreyTransparent = { 211, 211, 211, 128 };
        const Vector3& position = topFaceGrid[4];
        Vector3 adjustedPosition = position;
        adjustedPosition.y += 1.8f;
        DrawBillboard(camera, target.texture, adjustedPosition, 1.0f, WHITE);
        }
        if (drop == true) {
            rotation += 1.0f;
            const Vector3& position = topFaceGrid[4];
            Sprite_drop.position.x = position.x;
            Sprite_drop.position.y = position.y;
            DrawTextureEx(Sprite_drop.texture, Sprite_drop.position, rotation, 1.0f, WHITE);
        }
        if (set_incantation == true) {
            Vector3 adjustedPosition = position2;
            DrawBillboard(camera, incantation.texture, adjustedPosition, incantation.scale, WHITE);
        }
   }

   void Cube::dropping(int id_ressources) {
        drop = true;
        if (id_ressources == 1) {
            Sprite_drop = Sprite_linemate;
        }
   }

     void Cube::SetSelected(bool selected) {
        isSelected = selected;
    }
    bool Cube::CheckCollisionPointBox(Vector3 point, BoundingBox box) const {
    return (point.x >= box.min.x) && (point.x <= box.max.x) &&
           (point.y >= box.min.y) && (point.y <= box.max.y) &&
           (point.z >= box.min.z) && (point.z <= box.max.z);
    }

   bool Cube::IsMouseOver(const Vector3& mouseWorldPos) const {
        BoundingBox box = {
            { position.x - width / 2, position.y - height / 2, position.z - length / 2 },
            { position.x + width / 2, position.y + height / 2, position.z + length / 2 }
        };
        return CheckCollisionPointBox(mouseWorldPos, box);
    }

    void Cube::EraseSpriteByString(const std::string& identifier) {
    for (auto it = cellSprites.begin(); it != cellSprites.end(); ) {
        if (it->second.first == identifier) {
            it = cellSprites.erase(it);
            break;
        } else {
            ++it;
            }
        }
    }

    int Cube::CountSprites(std::string str) const {
    int count = 0;
    for (const auto& pair : cellSprites) {
        if (pair.second.first == str) {
            count++;
        }
    }
    return count;
    }

    void Cube::init_effect() {
        const Vector3& position = topFaceGrid[4];
        Vector3 adjustedPosition = position;
        adjustedPosition.y += 0.8f;
        Sprite sprite1;
        sprite1.texture = LoadTexture("./ressources/png/Skull.png");
        sprite1.position.x = adjustedPosition.x + 5.0f;
        sprite1.position.y = adjustedPosition.y + 5.0f;
        sprite1.scale = 1.0f;
        particlesMap["death"] = sprite1;

        Sprite Sprite_collect;
        Sprite_collect.texture = LoadTexture("./ressources/png/collect.png");
        Sprite_collect.scale = 1.0f;
        Sprite_collect.position.x = adjustedPosition.x + 5.0f;
        Sprite_collect.position.y = adjustedPosition.y + 5.0f;
        particlesMap["collect"] = Sprite_collect;

        Sprite Sprite_expulsion;
        Sprite_expulsion.texture = LoadTexture("./ressources/png/Lightning-Texture-1.png");
        Sprite_expulsion.scale = 1.0f;
        Sprite_expulsion.position.x = adjustedPosition.x + 5.0f;
        Sprite_expulsion.position.y = adjustedPosition.y + 5.0f;
        particlesMap["expulsion"] = Sprite_expulsion;
    }

 void Cube::update_effect(const std::string& key) {
    if (particlesMap.find("death") != particlesMap.end() && key == "death") {
        effect = particlesMap["death"];
    }

    if (particlesMap.find("collect") != particlesMap.end() && key == "collect") {
        effect = particlesMap["collect"];
    }
     if (particlesMap.find("expulsion") != particlesMap.end() && key == "expulsion") {
        effect = particlesMap["expulsion"];
    }
}

void Cube::set_broadcast(std::string str) {
    broadcast = str;
     Color transparent = { 0, 0, 0, 0 };
    Color lightGreyTransparent = { 211, 211, 211, 128 };
    target = LoadRenderTexture(1000, 500);
    BeginTextureMode(target);
    ClearBackground(transparent);
    DrawRectangle(0, 0, 1000, 500, lightGreyTransparent); 
    DrawTextEx(customFont, broadcast.c_str(), (Vector2){ 100, 50 }, 100, 2, WHITE);
    EndTextureMode();

}