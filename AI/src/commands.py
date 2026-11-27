##
## EPITECH PROJECT, 2024
## B-YEP-400-PAR-4-1-zappy-cheryne.benali
## File description:
## commandes
##

import time, sys, os, re
from AI.src.tcp_server import send_command, get_response
from AI.src.get_args import get_args
import numpy as np

class Connection:
    name = "nothing"
    welcome = "nothing"
    number_client_left = "nothing"
    map_x = "nothing"
    map_y = "nothing"

class Forward:
    response = "nothing"

class Left:
    response = "nothing"

class Right:
    response = "nothing"

class Look:
    response = "nothing"
    case_0 = "nothing"

class Inventory:
    food = 0
    linemate = 0
    deraumere = 0
    sibur = 0
    mendiane = 0
    phiras = 0
    thystame = 0

resource_map = {
    'food': 'food',
    'linemate': 'linemate',
    'deraumere': 'deraumere',
    'sibur': 'sibur',
    'mendiane': 'mendiane',
    'phiras': 'phiras',
    'thystame': 'thystame'
}

class Broadcast:
    response = "nothing"

class Connect_nbr:
    response = "nothing"

class Fork:
    response = "nothing"

class Eject:
    response = "nothing"

class Take:
    response = "nothing"

class Set:
    response = "nothing"

class Incantation:
    response = "nothing"
    level = "nothing"

class Level:
    lvl = 1

def server_response(res):
    if not res:
        print("no respond")
        return False
    if "ko" in res:
        print("cmd failed")
        return False
    return True

def cmd_broadcast(sock, message):
    command = f"Broadcast [{Connection.name}] {message}\n"
    print(command)
    res = send_command(command, sock)
    if server_response(res):
        Broadcast.response = res
        print(res)

def cmd_connection(args, sock):
    command = args.name + "\n"
    res = get_response(sock)
    Connection.welcome = res
    print(res)
    print(command)
    res = send_command(command, sock)
    print(res)
    # if res:
    #     Connection.name = args.name
    #     Connection.number_client_left = res.split("\n")[0]
    #     x_y = res.split("\n")[1]
    #     Connection.map_x = x_y.split()[0]
    #     Connection.map_y = x_y.split()[1]
    #     print(res)
    # else:
    #     print("failed to connect")

def cmd_forward(sock):
    command = "Forward\n"
    res = send_command(command, sock)
    if server_response(res):
        Forward.response = res
        print(Forward.response)

def cmd_left(sock):
    command = "Left\n"
    res = send_command(command, sock)
    if server_response(res):
        Left.response = res
        print(Left.response)

def cmd_right(sock):
    command = "Right\n"
    res = send_command(command, sock)
    if server_response(res):
        Right.response = res
        print(Right.response)

def cmd_look(sock):
    command = "Look\n"
    res = send_command(command, sock)
    if server_response(res):
        removebrackets = res.replace('[', '').replace(']', '').replace('\n', '')
        Look.response = removebrackets.split(",")
        Look.case_0 = Look.response[0]
        print(res)

def cmd_inventory(sock):
    command = "Inventory\n"
    res = send_command(command, sock)
    if server_response(res):
        res_cleaned = res.replace('[', '').replace(']', '').replace('\n', '')
        regex = r"(\w+)\s(\d+)"
        matches = re.findall(regex, res_cleaned)
        for match in matches:
            resource, quantity = match
            if resource in resource_map:
                setattr(Inventory, resource_map[resource], int(quantity))
        print(res)

def cmd_connect_nbr(sock):
    command = "Connect_nbr\n"
    res = send_command(command, sock)
    if server_response(res):
        Connect_nbr.response = res
        print(res)

def cmd_fork(sock):
    command = "Fork\n"
    res = send_command(command, sock)
    if server_response(res):
        Fork.response = res
        print(res)

def cmd_eject(sock):
    command = "Eject\n"
    res = send_command(command, sock)
    Eject.response = res
    print(res)

def cmd_take(sock, item):
    command = f"Take {item}\n"
    res = send_command(command, sock)
    if server_response(res):
        Take.response = res
        print(res)
    return res

def cmd_set(sock, item):
    command = f"Set {item}\n"
    res = send_command(command, sock)
    if server_response(res):
        Set.response = res
        print(res)

def cmd_incantation(sock):
    command = "Incantation\n"
    res = send_command(command, sock)
    Incantation.response = res
    print(res)
    res = send_command(command, sock)
    test = res.split("\n")
    Incantation.level = test[0]
    print(Incantation.level)
