/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** Communicate
*/

#ifndef COMMUNICATE_HPP_
    #define COMMUNICATE_HPP_
    #include <string>
    #include <iostream>
    #include <string>
    #include <cstring>
    #include <queue>
    #include <condition_variable>
    #include <stdexcept>
    #include <mutex>
    #include <condition_variable>
    #include "Encapsulation.hpp"

#define BUFFER_SIZE 1024

class Communicate {
    public:
        Communicate();
        ~Communicate();
        int GraphicalClient(std::string hostname, int port);
        void HandleCommunication(int sockfd);
        void RunRecieveCommands(Encapsulation::ServerFunction Encapsulation);
        std::queue<std::string> getCommands();
        bool hasCommands() const;
        std::string getNextCommand();
        void StopCommunication();
    protected:
    private:
        char _buffer[BUFFER_SIZE];
        std::queue<std::string> _queueCommands;
        int _sockfd;
        mutable std::mutex _queueMutex;
        std::condition_variable _queueCondVar;
        bool _stopCommunication;
        std::thread _receiveThread; 
};

#endif /* !COMMUNICATE_HPP_ */
