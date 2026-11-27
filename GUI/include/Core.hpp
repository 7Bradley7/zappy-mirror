/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Core
*/

#ifndef CORE_HPP_
#define CORE_HPP_

#include "Button.hpp"
#include "rlgl.h"
#include "raymath.h"
#include "Text.hpp"
#include <cstring>
#include <map>
#include "Menu.hpp"
//#include "Cube.hpp"
#include "Team.hpp"
#include "Game.hpp"

#include <iostream>
#include <map>
#include <raylib.h>
#include <rlgl.h>
#include <sstream>
#include <string>

class Core {
    public:
        Core();
        ~Core() = default;

        void main_loop(char **argv);
        void start_thread();

    protected:
    private:
    std::string state;
    bool start;
};

#endif /* !CORE_HPP_ */
