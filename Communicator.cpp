#include "Communicator.h"
#include "IRequestHandler.h"
#include "LoginRequestHandler.h"

#include <iostream>
#include <thread>
#include <vector>
#include <exception>


#define BUFFER_SIZE 500
#define PORT 5050

using json = nlohmann::json;

Communicator::Communicator()
    : m_clients(std::map<SOCKET, IRequestHandler*>()), m_handlerFactory(RequestHandlerFactory())
{
}

void Communicator::bindAndListen()
{
    try
    {
        WSADATA wsData;
        WORD ver = MAKEWORD(2, 2);
        int ws = WSAStartup(ver, &wsData);

        if (ws != 0)
        {
            std::cerr << "Can't initialize winsock. Error: " << ws << std::endl;
            return;
        }
        handleRequests();
        WSACleanup();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in bindAndListen: " << e.what() << std::endl;
    }
    catch (...)
    {
        std::cerr << "Unknown exception in bindAndListen" << std::endl;
    }
}

void Communicator::handleRequests()
{
    try
    {
        SOCKET listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (listener == INVALID_SOCKET)
        {
            std::cerr << "Error creating socket. Error code: " << WSAGetLastError() << std::endl;
            return;
        }

        std::cout << "Waiting for user!" << std::endl;

        sockaddr_in hint{};
        hint.sin_family = AF_INET;
        hint.sin_port = htons(PORT);
        hint.sin_addr.S_un.S_addr = INADDR_ANY;

        if (bind(listener, (sockaddr*)&hint, sizeof(hint)) == SOCKET_ERROR)
        {
            std::cerr << "Bind failed with error: " << WSAGetLastError() << std::endl;
            closesocket(listener);
            return;
        }

        if (listen(listener, SOMAXCONN) == SOCKET_ERROR)
        {
            std::cerr << "Listen failed with error: " << WSAGetLastError() << std::endl;
            closesocket(listener);
            return;
        }

        while (true)
        {
            sockaddr_in client{};
            int clientSize = sizeof(client);
            SOCKET cSock = accept(listener, (sockaddr*)&client, &clientSize);
            if (cSock == INVALID_SOCKET)
            {
                std::cerr << "Error accepting client. Error code: " << WSAGetLastError() << std::endl;
                continue;
            }

            startThreadForNewClient(cSock);
        }

        closesocket(listener);
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in handleRequests: " << e.what() << std::endl;
    }
    catch (...)
    {
        std::cerr << "Unknown exception in handleRequests" << std::endl;
    }
}

void Communicator::startThreadForNewClient(const SOCKET& user)
{
    std::thread([this, user]() {
        try
        {
            std::cout << "Thread started for client: " << user << std::endl;

            char buffer[1024];
            while (true)
            {
                int bytesReceived = recv(user, buffer, sizeof(buffer), 0);
                if (bytesReceived <= 0)
                {
                    std::cout << "Client disconnected: " << user << std::endl;
                    closesocket(user);
                    break;
                }

                std::string receivedMsg(buffer, bytesReceived);
                std::cout << "Received from client " << user << ": " << receivedMsg << std::endl;

                handleMessage(user, receivedMsg);
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Exception in client thread for socket " << user << ": " << e.what() << std::endl;
        }
        catch (...)
        {
            std::cerr << "Unknown exception in client thread for socket " << user << std::endl;
        }

        closesocket(user);
        std::cout << "Client thread ended for socket: " << user << std::endl;
        }).detach();
}

void Communicator::handleMessage(SOCKET user, const std::string& message)
{
    try
    {
        json j = json::parse(message);

        std::string type = j.value("type", "");

        if (type == "login")
        {
            std::string username = j.value("username", "");
            std::string password = j.value("password", "");

            std::cout << "Handling login for user: " << username << std::endl;
            // todo insert DB check and fix protocol

            std::string response = R"({"status":"success","message":"Logged in successfully"})";
            send(user, response.c_str(), response.size(), 0);
        }
        else if (type == "signup")
        {
            std::string username = j.value("username", "");
            std::string password = j.value("password", "");
            std::string email = j.value("email", "");

            std::cout << "Handling signup for user: " << username << " | " << email << std::endl;
        // todo make acual request
            std::string response = R"({"status":"success","message":"Signed up successfully"})";
            send(user, response.c_str(), response.size(), 0);
        }
        else
        {
            std::cerr << "Unknown message type received: " << type << std::endl;
        // todo make acual request
            std::string response = R"({"status":"error","message":"Unknown request type"})";
            send(user, response.c_str(), response.size(), 0);
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "JSON parse error from client " << user << ": " << e.what() << std::endl;
        // todo make acual request

        std::string response = R"({"status":"error","message":"Invalid JSON format"})";
        send(user, response.c_str(), response.size(), 0);
    }
}
