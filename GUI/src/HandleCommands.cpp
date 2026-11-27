/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** HandleCommands
*/

#include "HandleCommands.hpp"
#include "Game.hpp"

void handleMsz(const std::string& command, Game &game);
void handleBct(const std::string& command, Game &game);
void handleMct(const std::string& command, Game &game);
void handleTna(const std::string& command, Game &game);
void handlePnw(const std::string& command, Game &game);
void handlePpo(const std::string& command, Game &game);
void handlePlv(const std::string& command, Game &game);
void handlePin(const std::string& command, Game &game);
void handlePex(const std::string& command, Game &game);
void handlePbc(const std::string& command, Game &game);
void handlePic(const std::string& command, Game &game);
void handlePie(const std::string& command, Game &game);
void handlePfk(const std::string& command, Game &game);
void handlePdr(const std::string& command, Game &game);
void handlePgt(const std::string& command, Game &game);
void handlePdi(const std::string& command, Game &game);
void handleEnw(const std::string& command, Game &game);
void handleEbo(const std::string& command, Game &game);
void handleEdi(const std::string& command, Game &game);
void handleSgt(const std::string& command, Game &game);
void handleSst(const std::string& command, Game &game);
void handleSeg(const std::string& command, Game &game);
void handleSmg(const std::string& command, Game &game);
void handleSuc(const std::string& command, Game &game);
void handleSbp(const std::string& command, Game &game);

HandleCommands::HandleCommands(Game &game)
{
    _commandHandlers = {
        {std::regex(R"(msz\s+(\d+)\s+(\d+))"), handleMsz},
        {std::regex(R"(bct\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+))"), handleBct},
        {std::regex(R"(tna\s+(\w+))"), handleTna},
        {std::regex(R"(pnw\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\S+))"), handlePnw},
        {std::regex(R"(ppo\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+))"), handlePpo},
        {std::regex(R"(plv\s+(\d+)\s+(\d+))"), handlePlv},
        {std::regex(R"(pin\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+))"), handlePin},
        {std::regex(R"(pex\s+(\d+))"), handlePex},
        {std::regex(R"(pbc\s+(\d+)\s+(.*))"), handlePbc},
        {std::regex(R"(pic\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)(?:\s+(\d+))*)"), handlePic},
        {std::regex(R"(pie\s+(\d+)\s+(\d+)\s+(\d+))"), handlePie},
        {std::regex(R"(pfk\s+(\d+))"), handlePfk},
        {std::regex(R"(pdr\s+(\d+)\s+(\w+))"), handlePdr},
        {std::regex(R"(pgt\s+(\d+)\s+(\w+))"), handlePgt},
        {std::regex(R"(pdi\s+(\d+))"), handlePdi},
        {std::regex(R"(enw\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+))"), handleEnw},
        {std::regex(R"(ebo\s+(\d+))"), handleEbo},
        {std::regex(R"(edi\s+(\d+))"), handleEdi},
        {std::regex(R"(sgt\s+(\d+))"), handleSgt},
        {std::regex(R"(sst\s+(\d+))"), handleSst},
        {std::regex(R"(seg\s+(\d+))"), handleSeg},
        {std::regex(R"(smg\s+(.*))"), handleSmg},
        {std::regex(R"(suc)"), handleSuc},
        {std::regex(R"(sbp)"), handleSbp},
    };
}

HandleCommands::~HandleCommands()
{
}

void HandleCommands::processCommand(const std::string& command, Game &game) {
    for (const auto& handler : _commandHandlers) {
        if (std::regex_match(command, handler.first)) {
            handler.second(command, game);
            return;
        }
    }
    std::cout << "Command not recognized" << std::endl;
}

void handleMsz(const std::string& command, Game &game) {
    Texture2D topTexture = LoadTexture("./ressources/png/Hillsone.png");
    Texture2D bottomTexture = LoadTexture("./ressources/png/Hillsone.png");
    Texture2D frontTexture = LoadTexture("./ressources/png/Hillsone.png");
    Texture2D backTexture = LoadTexture("./ressources/png/Hillsone.png");
    Texture2D leftTexture = LoadTexture("./ressources/png/Hillsone.png");
    Texture2D rightTexture = LoadTexture("./ressources/png/Hillsone.png");

    size_t pos = command.find(' ');
    std::string sizeStr = command.substr(pos + 1);
    pos = sizeStr.find(' ');
    std::string gridRowStr = sizeStr.substr(0, pos);
    std::string gridColumnStr = sizeStr.substr(pos + 1);
    int gridRows = std::stoi(gridRowStr);
    int gridColumns = std::stoi(gridColumnStr);
    float cubeSize = 1.0f;

    for (int x = 0; x < gridColumns; x++) {
        for (int z = 0; z < gridRows; z++) {
            Vector3 position = { x * cubeSize, 0.0f, z * cubeSize };
            Cube newCube = Cube(topTexture, bottomTexture, frontTexture, backTexture, leftTexture, rightTexture, position, cubeSize, cubeSize, cubeSize);
            game.cubeMap.emplace(std::make_pair(x, z), newCube);
        }
    }

}

void handleBct(const std::string& command, Game &game) {
    
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int x = std::stoi(parts[1]);
    int y = std::stoi(parts[2]);
    int q0 = std::stoi(parts[3]);
    int q1 = std::stoi(parts[4]);
    int q2 = std::stoi(parts[5]);
    int q3 = std::stoi(parts[6]);
    int q4 = std::stoi(parts[7]);
    int q5 = std::stoi(parts[8]);
    int q6 = std::stoi(parts[9]);
    auto it = game.cubeMap.find({x, y});
    if (it == game.cubeMap.end()) {
        std::cerr << "Cube not found at (" << x << ", " << y << ")." << std::endl;
        return;
    }
    it->second.contentOfTiles(q0, q1, q2, q3, q4, q5, q6);
}

void handleMct(const std::string& command, Game &game) {

}

void handleTna(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    std::string name = parts[1];
    game.add_team(name);
    
}

void handlePnw(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player_nb = std::stoi(parts[1]);
    int x = std::stoi(parts[2]);
    int y = std::stoi(parts[3]);
    int o  = std::stoi(parts[4]);
    int lvl = std::stoi(parts[5]);
    std::string name = parts[6];
    game.add_player(player_nb, x, y, o, lvl, name);
}

void handlePpo(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player_nb = std::stoi(parts[1]);
    int x = std::stoi(parts[2]);
    int y = std::stoi(parts[3]);
    int o  = std::stoi(parts[4]);
    
    game.update_pos(player_nb, x, y, o);
}

void handlePlv(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player_nb = std::stoi(parts[1]);
    int lvl = std::stoi(parts[2]);

    game.update_lvl(player_nb, lvl);
}

void handlePin(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player = std::stoi(parts[1]);
    int x = std::stoi(parts[2]);
    int y = std::stoi(parts[3]);
    int q0 = std::stoi(parts[4]);
    int q1 = std::stoi(parts[5]);
    int q2 = std::stoi(parts[6]);
    int q3 = std::stoi(parts[7]);
    int q4 = std::stoi(parts[8]);
    int q5 = std::stoi(parts[9]);
    int q6 = std::stoi(parts[10]);

    game.update_inventory(player, q0, q1, q2, q3, q4, q5, q6);  
}

void handlePex(const std::string& command, Game &game) {
    std::cout << "Handling pex command: " << command << std::endl;
   // pex #n\n
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player = std::stoi(parts[1]);

    game.expulsion(player);


}

void handlePbc(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player = std::stoi(parts[1]);
    std::string msg = parts[2];

    game.broadcast(player, msg);
}

void handlePic(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int x = std::stoi(parts[1]);
    int y = std::stoi(parts[2]);
    int lvl = std::stoi(parts[3]);
    int player = std::stoi(parts[4]);

    game.incantation(x, y, player);
}

void handlePie(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int x = std::stoi(parts[1]);
    int y = std::stoi(parts[2]);
    int lvl = std::stoi(parts[3]);

    game.end_incantation(x, y);
}

void handlePfk(const std::string& command, Game &game) {
    std::cout << "Handling pfk command: " << command << std::endl;

    /*std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player_nb = std::stoi(parts[1]);

    game.add_egg(player_nb);*/

}

void handlePdr(const std::string& command, Game &game) {
    /*std::cout << "Handling pdr command: " << command << std::endl;
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player_nb = std::stoi(parts[1]);
    int ressource = std::stoi(parts[2]);
    
    game.ressource_drop(player_nb, ressource);
*/
}

void handlePgt(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int player_nb = std::stoi(parts[1]);
    int i = std::stoi(parts[2]);
    
    game.collecting(player_nb, i);
}

void handlePdi(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int id_player = std::stoi(parts[1]);

    game.update_player(id_player);
}

void handleEnw(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int id_egg = std::stoi(parts[1]);
    int player_nb = std::stoi(parts[2]);
    int x = std::stoi(parts[3]);
    int y = std::stoi(parts[4]);

    game.add_egg(player_nb, id_egg, x, y);
}

void handleEbo(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int id_egg = std::stoi(parts[1]);

    game.update_egg(id_egg);
}

void handleEdi(const std::string& command, Game &game) {
    std::istringstream stream(command);
    std::vector<std::string> parts;
    std::string part;

    while (stream >> part) {
        parts.push_back(part);
    }
    int id_egg = std::stoi(parts[1]);

    game.update_egg(id_egg);

}

void handleSgt(const std::string& command, Game &game) {
    std::cout << "Handling sgt command: " << command << std::endl;

}

void handleSst(const std::string& command, Game &game) {
    std::cout << "Handling sst command: " << command << std::endl;
}

void handleSeg(const std::string& command, Game &game) {
    std::cout << "Handling seg command: " << command << std::endl;
    game.state = "end";
}

void handleSmg(const std::string& command, Game &game) {
    std::cout << "Handling smg command: " << command << std::endl;
}

void handleSuc(const std::string& command, Game &game) {
    std::cout << "Handling suc command: " << command << std::endl;
}

void handleSbp(const std::string& command, Game &game) {
    std::cout << "Handling sbp command: " << command << std::endl;
}
   
