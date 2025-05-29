#pragma once
#include "Communicator.h"
#include "RequestHandlerFactory.h" 

class Server {
public:
    Server(sqliteDataBase* db);
    ~Server();

    void start();
    void stop();

private:
    RequestHandlerFactory m_handlerFactory;  
    Communicator m_communicator;              
    bool m_isRunning;
};
