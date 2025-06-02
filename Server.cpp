#include "Server.h"
#include <iostream>

Server::Server(sqliteDataBase* db, RoomManager& roomManager) : m_isRunning(false) , m_communicator(db,roomManager) , m_handlerFactory(db,roomManager) {
}

Server::~Server() {
    stop();
}

void Server::start() {
    if (m_isRunning) {
        std::cout << "Server is already running!" << std::endl;
        return;
    }

    std::cout << "Starting server..." << std::endl;
    m_isRunning = true;

    // Start the Communicator
    m_communicator.bindAndListen();  // This will begin handling requests
    std::cout << "Server started successfully!" << std::endl;
}

void Server::stop() 
{
    if (!m_isRunning) {
        std::cout << "Server is not running!" << std::endl;
        return;
    }

    std::cout << "Stopping server..." << std::endl;
    m_isRunning = false;

}
