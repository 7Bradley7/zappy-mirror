/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** Communicate
*/

#include "Encapsulation.hpp"
#include "Communicate.hpp"
#include "HandleCommands.hpp"

Communicate::Communicate() : _stopCommunication(false) {}

Communicate::~Communicate() {
    StopCommunication();
}

std::vector<std::string> splitCommand(const std::string& input) {
    std::vector<std::string> result;
    std::istringstream iss(input);
    std::string line;
    
    while (std::getline(iss, line, '\n')) {
        result.push_back(line);
    }

    return result;
}

int Communicate::GraphicalClient(std::string hostname, int port)
{
    Encapsulation::ServerFunction Encapsulation;
    int sockfd = Encapsulation.SetClient(hostname, port);

    return sockfd;
}

void Communicate::RunRecieveCommands(Encapsulation::ServerFunction Encapsulation) {
    while (!_stopCommunication) {
        Encapsulation.RecieveMessage(_buffer, _sockfd);
        
        std::string serverMessage(_buffer);
        std::cout << "Received message: " << serverMessage << "\nEND\n" << std::endl;
        auto split = splitCommand(serverMessage);
        
        std::lock_guard<std::mutex> lock(_queueMutex);
        for (const std::string& str : split) {
            _queueCommands.push(str);
        }
        _queueCondVar.notify_one();
    }
}

void Communicate::HandleCommunication(int sockfd) {
    _sockfd = sockfd;
    _stopCommunication = false;
    Encapsulation::ServerFunction Encapsulation;

    _receiveThread = std::thread([this, Encapsulation]() { RunRecieveCommands(Encapsulation); });
}

std::queue<std::string> Communicate::getCommands()
{
    return _queueCommands;
}

bool Communicate::hasCommands() const
{
    return !_queueCommands.empty();
}

std::string Communicate::getNextCommand()
{
    if (!_queueCommands.empty()) {
        std::string cmd = _queueCommands.front();
        _queueCommands.pop();
        return cmd;
    }
    return "";
}

void Communicate::StopCommunication() {
    _stopCommunication = true;
    if (_receiveThread.joinable()) {
        _receiveThread.join();
    }
    if (_sockfd != -1) {
        close(_sockfd);
        _sockfd = -1;
    }
    std::cout << "DESTROYYY" << std::endl;
}