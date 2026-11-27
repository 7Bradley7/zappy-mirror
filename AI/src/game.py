##
## EPITECH PROJECT, 2024
## B-YEP-400-PAR-4-1-zappy-cheryne.benali
## File description:
## game
##

import sys, time
from AI.src.commands import *
from AI.src.tcp_server import get_response

class MyTeam:
    team = "nothing"

def init_workers(sock):
    cmd_fork(sock)
    MyTeam.team = Connection.name

# def find_or_create_boss(sock):
#     print("he2")
#     cmd_broadcast(sock, "TEAM LEADER?")
#     response = get_response(sock)
#     if "I am the TEAM LEADER" in response:
#         return False
#     else:
#         turn_into_team_leader(sock)
#         return True

def turn_into_team_leader(sock):
    # handle broadcast resp
    cmd_broadcast(sock, "I am the TEAM LEADER")
    return 0

def game_loop(sock, args):
    # is_team_leader = find_or_create_boss(sock)
    # if is_team_leader:
    #     while True:
    #         routine(sock)
    # else:
    #     while True:
    #         time.sleep(1)
    routine(sock)

def can_level_up(sock):
    cmd_inventory(sock)
    if Level.lvl == 1:
        if Inventory.linemate > 0:
            cmd_set(sock, "linemate")
            return True
    return False

def routine(sock):
    init_workers(sock)
    cmd_look(sock)
    collect_resources(sock)
    while True:
        if can_level_up(sock):
            cmd_incantation(sock)
        else:
            linemate = 0
            food = 0
            for i in range(1, len(Look.response)):
                if "linemate" in Look.response[i]:
                    linemate = i
                    break
            for i in range(1, len(Look.response)):
                if "food" in Look.response[i]:
                    food = i
                    break
            if linemate == 1:
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
                cmd_left(sock)
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
            elif linemate == 2:
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
            elif linemate == 3:
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
                cmd_right(sock)
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
            elif food == 1:
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
                cmd_left(sock)
                cmd_look(sock)
                collect_resources(sock)
            elif food == 2:
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
            elif food == 3:
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
                cmd_right(sock)
                cmd_look(sock)
                collect_resources(sock)
            else:
                cmd_forward(sock)
                cmd_look(sock)
                collect_resources(sock)
def collect_resources(sock):
    for item in ["food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"]:
        if item in Look.case_0:
            cmd_take(sock, item)