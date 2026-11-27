/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Game
*/

#include "Game.hpp"

Game::Game() {
        game_init();
        this->mapZoomFactor = 1.0f;
        this->backgroundZoomFactor = 1.0f;
        this->i = 0;
        this->team_id = 0;
        this->state = "";
        this->model = LoadModel("./minecraft_-_steve/scene.gltf");
}

void Game::drawCubeMap(const Camera& camera, float timer) {
    for (auto& pair : cubeMap) {
        Cube& cube = pair.second;
        cube.timer = timer;
        cube.Draw(camera);
    }
}

bool Game::IsButtonClicked(Button button) {
    Vector2 mousePoint = GetMousePosition();
    return (CheckCollisionPointRec(mousePoint, button.rect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON));
}

void Game::draw_player() {
    for (auto& pair : team) {
        int key = pair.first;
        TeamInformation& teamInfo = pair.second;
        for (auto& team: teamInfo.all_player) {
            std::pair<int, int> key(team._x, team._y);
            Cube& cube = cubeMap[key];
            float playerWidth = 0.03f;
            float playerHeight = 0.03f;
            float playerLength = 0.03f;
            Quaternion playerOrientation;
            if (team._orientation == 1) {
                playerOrientation = QuaternionFromEuler(80.0f, 0.0f, 00.0f);
            }
            if (team._orientation == 2) {
                playerOrientation = QuaternionFromEuler(80.0f, 80.0f, 0.0f);
            }
            if (team._orientation == 3) {
                playerOrientation = QuaternionFromEuler(80.0f, 160.0f, 0.0f);
            }
            if (team._orientation == 4) {
                playerOrientation = QuaternionFromEuler(80.0f, 80.0f, 0.0f);
            }
            cube.draw_player(playerWidth, playerHeight, playerLength, playerOrientation, team._x, team._y + 0.5f, 0.0f, model);
            }
        }
}

void Game::CheckCubeClick(const Camera& camera) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePosition = GetMousePosition();
        Ray ray = GetScreenToWorldRay(mousePosition, camera);
        for (auto& cubes : cubeMap) {
            cubes.second.SetSelected(false);
        }
        float closestHitDistance = std::numeric_limits<float>::max();
        Cube* selectedCube = nullptr;
        for (auto& cubes : cubeMap) {
            auto& cube = cubes.second;
            BoundingBox box = {
                { cube.position.x - cube.width / 2, cube.position.y - cube.height / 2, cube.position.z - cube.length / 2 },
                { cube.position.x + cube.width / 2, cube.position.y + cube.height / 2, cube.position.z + cube.length / 2 }
            };
            RayCollision collision = GetRayCollisionBox(ray, box);
            if (collision.hit && collision.distance < closestHitDistance) {
                closestHitDistance = collision.distance;
                selectedCube = &cube;
            }
        }
        if (selectedCube != nullptr) {
            selectedCube->SetSelected(true);
        }
    }
}

void Game::handle_map_info() {
    std::string str = "";
    std::string player_str = "";
    std::string egg_str = " ";
    for (auto& cubes : cubeMap) {
        auto& cube = cubes.second;
        if (cube.isSelected == true) {
            str = "x " + std::to_string(cubes.first.first) + " y " + std::to_string(cubes.first.second) + "\n\n" + "FOOD " + std::to_string(cube._food) + "\n"
            "LINEMATE " + std::to_string(cube._linemate) + "\nDERAUMERE " + std::to_string(cube._deraumere)
            + "\nSIBUR " +  std::to_string(cube._sibur) + "\nMENDIANE " + std::to_string(cube._mendiane)
            + "\nPHIRAS " + std::to_string(cube._phiras) + "\nTHYSTAME " + std::to_string(cube._thystame) + "\n\n";
            for (int value : cube.egg) {
                str += "EGG ID " + std::to_string(value) + "\n";
            }
            for (auto& pair : team) {
                int key = pair.first;
                TeamInformation& teamInfo = pair.second;
                for (auto& player: teamInfo.all_player) {
                    if (player._x == cubes.first.first && player._y == cubes.first.second) {
                            player_str +=  "player " + std::to_string(player._player) + " is on the case\n";
                    }
                }
            }
        }
    }
    Color transparent = { 0, 0, 0, 0 };
    Rect _rect(30, 50, 200, 900, transparent, transparent, 1.0f);
    DrawText(str.c_str(), _rect.x + 10, _rect.y, 20, WHITE);
    Rect _rectPlayer(30, 500, 200, 900, transparent, transparent, 1.0f);
    DrawText(player_str.c_str(), _rectPlayer.x + 10, _rectPlayer.y, 20, WHITE);
    Rect _rectegg(30, 500, 200, 900, transparent, transparent, 1.0f);
    DrawText(egg_str.c_str(), _rectegg.x + 10, _rectegg.y, 20, WHITE);
}

void Game::game_draw() {
    timer += GetFrameTime();
    Vector2 mousePosition = GetMousePosition();
    Vector2 mouseDelta = Vector2Subtract(mousePosition, lastMousePosition);
    lastMousePosition = mousePosition;

    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        camera.target.x -= mouseDelta.x * 0.08f;
        camera.target.y -= mouseDelta.y * 0.08f;
    }
    float zoomChange = (float)GetMouseWheelMove() * 0.1f;
    mapZoomFactor += zoomChange;
    backgroundZoomFactor = 1.0f / mapZoomFactor;
    Vector3 direction = Vector3Subtract(camera.position, camera.target);
    direction = Vector3Scale(direction, 1.0f + zoomChange);
    camera.position = Vector3Add(camera.target, direction);

    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawFPS(10, 10);
    for (const auto& pair : all_sprite) {
        auto sprite = pair.second;
        DrawTextureEx(sprite.texture, { sprite.position.x, sprite.position.y}, 0, sprite.scale, WHITE);
    } 
    CheckCubeClick(camera);
    BeginMode3D(camera);
    drawCubeMap(camera, timer);
    draw_player();
    EndMode3D();
    for (const auto& pair : all_rect) {
        auto rect = pair.second;
        rect.draw();
    }
    handle_map_info();
    if (IsButtonClicked(next)) {
        i += 1;
    }
    if (IsButtonClicked(prec)) {
        if (i == 0) {
            i = 0;
        } else {
        i -= 1;
        }
    }
    team[i].draw();
    next.draw();
    prec.draw();
    EndDrawing();
}

void Game::add_player(int player, int x, int y, int o, int lvl, std::string name) {
    for (auto& pair : team) {
        if (pair.second._name == name) {
            pair.second.add(player, x, y, o, lvl);
            return;
        }
    }
}

void Game::game_init() {
    Color transparent = { 0, 0, 0, 0 };
    Color beige = {255, 255, 255, 80};
    Button button1(0, 0, 300, 1000, beige, transparent);
    all_rect.push_back({"rect", button1});
    Font buttonFont = LoadFont("/home/Jade/2eme_année/B-YEP-400-PAR-4-1-zappy-cheryne.benali/venite-adoremus-font/VeniteAdoremusStraight-Yzo6v.ttf");
    Button button2(0, 0, 300, 40, buttonFont ,BLACK, transparent, "map information", 20, WHITE);        
    all_rect.push_back({"rect2", button2});

    Texture2D texture = LoadTexture("./ressources/png/wallpaperflare.com_wallpaper.png");
    Sprite sprite;
    sprite.texture = texture;
    sprite.scale = 1.0f;
    float screenWidth = GetScreenWidth();
    float spriteWidth = texture.width * sprite.scale;
    sprite.position.x = (screenWidth - spriteWidth) / 2;
    sprite.position.y = 40.0f;
    all_sprite.push_back({"sprite", sprite});

    Button button3(1620, 0, 300, 1000, beige, transparent);
    all_rect.push_back({"rect3", button3});
    Button button4(1620, 0, 300, 40, buttonFont ,BLACK, transparent, "team information", 20, WHITE);        
    all_rect.push_back({"rect4", button4});

    Color dark_blue = { 59, 33, 110, 255};
    Button rect(1630, 100, 280, 900, dark_blue, transparent);
    all_rect.push_back({"rect5", rect});

    Sprite sprite6;
    Texture2D texture6 = LoadTexture("./ressources/png/two.png");
    sprite6.texture = texture6;
    sprite6.position = {400.0f, 40.0f };
    sprite6.scale = 3.0f;

    Sprite sprite5;
    Texture2D texture5 = LoadTexture("./ressources/png/one.png");
    sprite5.texture = texture5;
    sprite5.position = {400.0f, 40.0f };
    sprite5.scale = 3.0f;

    next = Button(1840, 40, 100, 100, buttonFont, BLANK, 50, sprite6, sprite6);
    prec = Button(1600, 42, 100, 100, buttonFont, BLANK, 50, sprite5, sprite5);

    camera = { 0 };
    camera.position = (Vector3){ 15.0f, 15.0f, 15.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    lastMousePosition = GetMousePosition();
}

void Game::update_pos(int player, int x, int y, int o) {
    for (auto& pair : team) {
        int key = pair.first;
        TeamInformation& teamInfo = pair.second;
        for (auto& team: teamInfo.all_player) {
            if (team._player == player) {
                team._x = x;
                team._y = y;
                team._orientation = o;
                team.update_pos();
            }
        }
    }
}

void Game::update_lvl(int player, int lvl) {
    for (auto& pair : team) {
    int key = pair.first;
    TeamInformation& teamInfo = pair.second;
        for (auto& team: teamInfo.all_player) {
            if (team._player == player) {
                team._lvl = lvl;
                team.update_lvl();
            }
        }
    }
}

void Game::update_player(int player) {
for (auto& pair : team) {
    int key = pair.first;
    TeamInformation& teamInfo = pair.second;
    auto it = teamInfo.all_player.begin();
    while (it != teamInfo.all_player.end()) {
        if (it->_player == player) {
            auto temp = cubeMap.find(std::make_pair(it->_x, it->_y));
            temp->second.timer = 0.0f;
            temp->second.update_effect("death");
            it = teamInfo.all_player.erase(it);
            } else {
                ++it;
            }
        }
    }
}


void Game::add_egg(int player_nb, int id_egg, int x, int y) {
    for (auto& pair : team) {
    int key = pair.first;
    TeamInformation& teamInfo = pair.second;
    for (auto& team: teamInfo.all_player) {
        if (team._player == player_nb) {
                Cube& cube = cubeMap[std::make_pair(team._x, team._y)];
                cube.add_content("egg");
                cube.egg.push_back(id_egg);
            }
        }
    }
}

void Game::update_egg(int id_egg) { 
    for (auto& entry : cubeMap) {
        for (int value : entry.second.egg) {
            if (value == id_egg) {
                entry.second.update_effect("death");
                std::vector<int>& eggVector = entry.second.egg;
                eggVector.erase(std::remove(eggVector.begin(), eggVector.end(), id_egg), eggVector.end());
            }
        }
        if (entry.second.egg.empty()) {
            entry.second.erase_sprite("egg");
        }
    }
}

    void Game::update_inventory(int player, int food, int linemate, int deraumere, int sibur, int mendiane, int phiras, int thystame) {
        for (auto& pair : team) {
            int key = pair.first;
            TeamInformation& teamInfo = pair.second;
            for (auto& team: teamInfo.all_player) {
                if (team._player == player) {
                    team.food = food;
                    team.linemate = linemate;
                    team.deraumere = deraumere;
                    team.mendiane = mendiane;
                    team.phiras = phiras;
                    team.sibur = sibur;
                    team.update_inventory();
                }
            }
        }
    }

void Game::add_team(std::string& team_name) {
    TeamInformation team1(team_name);
    team[team_id] = team1;
    team_id += 1;
}

void Game::collecting(int player_nb, int id) {
    for (auto& pair : team) {
    int key = pair.first;
    TeamInformation& teamInfo = pair.second;
    for (auto& team: teamInfo.all_player) {
        if (team._player == player_nb) {
            Cube& cube = cubeMap[std::make_pair(team._x, team._y)];
            cube.timer = 0.0f;
            cube.update_effect("collect");
            break;
            }
        }
    }
}

void Game::expulsion(int player_nb) {
     for (auto& pair : team) {
    int key = pair.first;
    TeamInformation& teamInfo = pair.second;
    for (auto& team: teamInfo.all_player) {
        if (team._player == player_nb) {
            Cube& cube = cubeMap[std::make_pair(team._x, team._y)];
            cube.timer = 0.0f;
            cube.update_effect("expulsion");
            break;
            }
        }
    }
}

void Game::broadcast(int player, std::string msg) {
    for (auto& pair : team) {
    int key = pair.first;
    TeamInformation& teamInfo = pair.second;
    for (auto& team: teamInfo.all_player) {
        if (team._player == player) {
            Cube& cube = cubeMap[std::make_pair(team._x, team._y)];
            cube.timer = 0.0f;
            cube.set_broadcast(msg);
            break;
            }
        }
    }
}

void Game::ressource_drop(int player, int id_ressource) {
    for (auto& pair : team) {
    int key = pair.first;
    TeamInformation& teamInfo = pair.second;
    for (auto& team: teamInfo.all_player) {
        if (team._player == player) {
            timer = 0.0f;
            Cube& cube = cubeMap[std::make_pair(team._x, team._y)];
            cube.dropping(id_ressource);
            break;
            }
        }
    }
}

void Game::incantation(int x, int y, int player) {
        for (auto& pair : team) {
    int key = pair.first;
    TeamInformation& teamInfo = pair.second;
    for (auto& team: teamInfo.all_player) {
        if (team._player == player) {
            timer = 0.0f;
            Cube& cube = cubeMap[std::make_pair(team._x, team._y)];
            std::cout << "y: " << team._x << "y: " << team._y;
            cube.start_incantation();
            break;
            }
        }
    }
}

void Game::end_incantation(int x, int y) {
    Cube& cube = cubeMap[std::make_pair(x, y)];
    cube.set_incantation = false;

}
