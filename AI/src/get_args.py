##
## EPITECH PROJECT, 2024
## B-YEP-400-PAR-4-1-zappy-cheryne.benali
## File description:
## args
##

import argparse
import sys

# gestion error -> exception args
# Exception error

def help():
    print("USAGE: ./zappy_ai -p port -n name -h machine")

def check_args(args):
    # args_len = len(args)

    if '--help' in sys.argv[1] or '-h' in sys.argv[1]:
        help()
        sys.exit(0)
    if args.port is None or args.name is None:
        help()
        sys.exit(0)
    if not (1 <= args.port <= 65535):
        print("Error: port must be between 1 and 65535")
        sys.exit(1)
    return args

def get_args():
    parser = argparse.ArgumentParser(exit_on_error=False, add_help=False)
    parser.add_argument('-p', '--port', type=int)
    parser.add_argument('-n', '--name', type=str)
    parser.add_argument('-h', '--host', type=str, default='localhost')
    args = parser.parse_args()
    check_args(args)
    return args
