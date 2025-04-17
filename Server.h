#pragma once
#include "Communicator.h"

class Server {
public:
    Server();
    ~Server();

    void start();
    void stop();

private:
    Communicator m_communicator;
    bool m_isRunning;
};
