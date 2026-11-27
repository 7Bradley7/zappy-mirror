#!/usr/bin/python3

import time, sys, threading, queue
from AI.src.tcp_server import send_command, connection
from AI.src.get_args import get_args
from AI.src.commands import (
    cmd_connection, cmd_forward, cmd_left, cmd_right, cmd_look, cmd_inventory,
    cmd_broadcast, cmd_fork, cmd_eject, cmd_take, cmd_set, cmd_incantation
)
from AI.src.game import game_loop

# gestion buffer
# recevoir toutes les commandes en même temps puis tout appliquer
# au lieu de recevoir commandes par commandes (comme pour les déplacements)
# gestion de la queue

def main():
    args = get_args()
    sock = connection(args)
    cmd_connection(args, sock)
    # game_loop(sock, args)

if __name__ == "__main__":
    main()
