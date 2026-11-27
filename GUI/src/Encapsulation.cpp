/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** Encapsulation
*/

#include "Encapsulation.hpp"

namespace Encapsulation {
    ServerFunction::ServerFunction()
    {
    }

    ServerFunction::~ServerFunction()
    {
    }

    int ServerFunction::SetClient(std::string hostname, int port)
    {
        int sockfd;
        struct sockaddr_in serv_addr;
        char buffer[BUFFER_SIZE];

        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0)
        {
            throw std::runtime_error("ERROR opening socket");
        }

        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(port);
        if (inet_pton(AF_INET, hostname.c_str(), &serv_addr.sin_addr) <= 0)
        {
            throw std::runtime_error("ERROR invalid server IP address");
        }

        if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        {
            throw std::runtime_error("ERROR connecting");
        }

        std::string authMessage = "GRAPHIC\n";
        if (write(sockfd, authMessage.c_str(), authMessage.length()) < 0)
        {
            throw std::runtime_error("ERROR sending authentication message");
        }

        return sockfd;
    }

    int ServerFunction::SocketEncapsulation(int domain, int type, int protocol)
    {
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);

        if (sockfd < 0) {
            perror("ERROR opening socket");
        }
        return sockfd;
    }

    void ServerFunction::ResetFdSet(fd_set &readfds, int &sockfd)
    {
        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);
        FD_SET(STDIN_FILENO, &readfds);
    }

    void ServerFunction::SelectEncapsulation(int maxfd, fd_set &readfds)
    {
        int activity = select(maxfd + 1, &readfds, nullptr, nullptr, nullptr);
        if (activity < 0 && errno != EINTR)
        {
            throw std::runtime_error("ERROR in select");
        }
    }

    bool ServerFunction::VerifyEventsServer(int sockfd, fd_set &readfds)
    {
        if (FD_ISSET(sockfd, &readfds))
        {
            return true;
        }
        return false;
    }

    void ServerFunction::RecieveMessage(char buffer[], int sockfd)
    {
        memset(buffer, 0, BUFFER_SIZE);
        int n = read(sockfd, buffer, BUFFER_SIZE - 1);
        if (n < 0)
        {
            throw std::runtime_error("ERROR reading from socket");
        }
        else if (n == 0)
        {
            std::cout << "Server closed the connection" << std::endl;
            setError(false);
            return;
        }
        setError(true);
        return;
    }
};
