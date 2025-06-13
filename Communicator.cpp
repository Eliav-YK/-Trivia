#include "Communicator.h"
#include "IRequestHandler.h"
#include "LoginRequestHandler.h"
#include <iostream>
#include <thread>
#include <vector>
#include <exception>
#include "IDataBase.h"

#define BUFFER_SIZE 1024
#define PORT 5050

using json = nlohmann::json;

Communicator::Communicator(sqliteDataBase* db, RoomManager& roomManager)
    : m_clients(std::map<SOCKET, IRequestHandler*>()),
    m_handlerFactory(RequestHandlerFactory(db, roomManager)) {}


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

        std::cout << "Server is listening on port " << PORT << "..." << std::endl;

        while (true)
        {
            sockaddr_in client{};
            int clientSize = sizeof(client);
            SOCKET clientSocket = accept(listener, (sockaddr*)&client, &clientSize);
            if (clientSocket == INVALID_SOCKET)
            {
                std::cerr << "Error accepting client. Error code: " << WSAGetLastError() << std::endl;
                continue;
            }

            std::cout << "Client connected: " << clientSocket << std::endl;
            startThreadForNewClient(clientSocket);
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
            char buffer[BUFFER_SIZE];

            while (true)
            {
                int bytesReceived = recv(user, buffer, sizeof(buffer), 0);
                if (bytesReceived <= 0)
                {
                    std::cout << "Client disconnected: " << user << std::endl;
                    closesocket(user);
                    m_clients.erase(user);
                    break;
                }

                std::string receivedMsg(buffer, bytesReceived);
                std::cout << "Received from " << user << ": " << receivedMsg << std::endl;

                handleMessage(user, receivedMsg);
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Exception in thread for socket " << user << ": " << e.what() << std::endl;
        }
        catch (...)
        {
            std::cerr << "Unknown exception in thread for socket " << user << std::endl;
        }

        closesocket(user);
        m_clients.erase(user);
        }).detach();
}

void Communicator::handleMessage(SOCKET user, const std::string& message)
{
    try
    {
        IRequestHandler* handler;

        if (m_clients.find(user) == m_clients.end())
        {
            handler = m_handlerFactory.createLoginRequestHandler();
            m_clients[user] = handler;
        }
        else
        {
            handler = m_clients[user];
        }

        std::cout << "[DEBUG] Current handler for user " << user << ": " << handler << std::endl;

        json j = json::parse(message);
        std::string type = j.value("type", "");

        unsigned int id = convertTypeToId(type);

        RequestInfo reqInfo;
        reqInfo.id = id;
        reqInfo.recivalTime = time(nullptr);
        reqInfo.buffer = std::vector<unsigned char>(message.begin(), message.end());
        RequestResult result = handler->handleRequest(reqInfo);
        std::cout << result.response << std::endl;
        send(user, result.response.c_str(), result.response.size(), 0);
        if (result.requestHandler != nullptr)
        {
            m_clients[user] = result.requestHandler;
        }

    }
    catch (const std::exception& e)
    {
        std::cerr << "Error in handleMessage: " << e.what() << std::endl;
        std::string error = R"({"response":"login: err_password_mismatch"})";
        send(user, error.c_str(), error.size(), 0);
    }
}


unsigned int Communicator::convertTypeToId(const std::string& type)
{
    static const std::unordered_map<std::string, unsigned int> typeToId = {
        { "login", REQUEST_LOGIN },
        { "signup", REQUEST_SIGNUP },
        { "signout", REQUEST_LOGOUT },
        { "get_rooms", REQUEST_GET_ROOMS },
        { "get_room_state", REQUEST_GET_ROOM_STATE },
        { "join_room", REQUEST_JOIN_ROOM },
        { "create_room", REQUEST_CREATE_ROOM },
        { "get_highscores", REQUEST_HIGH_SCORES},
        { "get_user_stats", REQUEST_HIGH_SCORE},
        { "leave_room",REQUEST_LEAVE_ROOM},
        {"close_room", REQUEST_CLOSE_ROOM},
        {"start_game", REQUEST_START_GAME},
		{"submit_answer", REQUEST_SUBMIT_ANSWER},
		{"get_game_results", REQUEST_GET_GAME_RESULTS},
		{"get_question", REQUEST_GET_QUESTION},
    };

    auto it = typeToId.find(type);
    if (it != typeToId.end())
    {
        std::cout << "[DEBUG] Received type: " << type << ", converted ID: " << it->second << std::endl;
        return it->second;
    }

    return REQUEST_ERROR; // fallback
}
