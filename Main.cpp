#include <iostream>
#include <thread>
#include <map>
#include <mutex>
#include <vector>
#include <cstring>
#include <iostream>
#include "LoginManager.h"
#include <WinSock2.h>
#define PORT 1252
#pragma comment(lib, "ws2_32.lib") // required to use the funcitons
std::map<SOCKET, LoginRequestHandler*> clients;
std::mutex clientsMutex;
bool serverRunning = true;

void handleClient(SOCKET clientSocket) 
{
    char buffer[1024] = { 0 };
    send(clientSocket, "Hello", 5, 0);
    int bytesRead = recv(clientSocket, buffer, 5, 0);
    if (bytesRead > 0) 
    {
        std::cout << "Received: " << std::string(buffer, bytesRead) << std::endl;
    }
    while (true)
    {
        int bytesRead = recv(clientSocket, buffer, 5, 0);
        if (bytesRead > 0) 
        {
            std::cout << "Received: " << std::string(buffer, bytesRead) << std::endl;
        }
        if (std::string(buffer, bytesRead) == "Hello")
        {
            send(clientSocket, "Hello", 5, 0);
        }
    }
    if (std::string(buffer, bytesRead) == "EXIT")
    {
        closesocket(clientSocket);
        clientsMutex.lock();
        clients.erase(clientSocket);
        clientsMutex.unlock();
        return;
    }

}

void startServer(int port) 
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) 
    {
        return;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) 
    {
        throw std::runtime_error("Socket creation failled");
        WSACleanup();
        return;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        throw std::runtime_error("Bind faillede");
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    if (listen(serverSocket, 5) == SOCKET_ERROR) 
    {
        throw std::runtime_error("listen bad");
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    std::cout << " Server is listening on port " << port << "..." << std::endl;
    while (serverRunning) 
    {
        SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket == INVALID_SOCKET) 
        {
            throw std::runtime_error("FailledAcceptingHim");
            continue;
        }

        clientsMutex.lock();
        clients[clientSocket] = new LoginRequestHandler();
        clientsMutex.unlock();

        std::thread(handleClient, clientSocket).detach();
    }
    closesocket(serverSocket);
    WSACleanup();
}

void consoleHandler() 
{
    std::string command;
    while (serverRunning) 
    {
        std::cin >> command;
        if (command == "EXIT") 
        {
            serverRunning = false;
            break;
        }
    }
}

int main() 
{
    std::thread serverThread(startServer, PORT);
    consoleHandler();
    serverThread.join();
    return 0;
}
