import socket, time, sys, threading, queue

IP = '127.0.0.1'

def get_response(sock):
    try:
        res = sock.recv(1024).decode()
        # print(f"res HERE: {res}")
        if "dead" in res:
            # print("here it's dead")
            res = sock.recv(1024).decode()
            print(res)
        return res
    except socket.error as e:
        # print(f"Error receiving data: {e}")
        return None

def connection(args):
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.connect((IP, args.port))
        return sock
    except socket.error as e:
        # print(f"Error connecting to server: {e}")
        sys.exit(1)

def send_command(command, sock):
    try:
        sock.sendall(command.encode())
        res = get_response(sock)
        if res is None:
            print("No response received from server.")
        return res
    except socket.error as e:
        # print(f"Error sending command '{command.strip()}': {e}")
        sys.exit(1)
