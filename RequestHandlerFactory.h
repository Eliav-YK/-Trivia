
#pragma once
#include "RoomManager.h"
#include "AllStructs.h"
#include "LoginManager.h"
#include <string>
#include "LoginRequestHandler.h"
#include "StatisticsManager.h"
class MenuRequestHandler;
class RequestHandlerFactory
{
public:

    RequestHandlerFactory();
    LoginRequestHandler* createLoginRequestHandler();
    MenuRequestHandler* createMenuRequestHandler(const std::string& username);
    LoginManager& getLoginManager();

private:
    LoginManager m_loginManager;
    RoomManager m_RoomManager;
    StatisticsManager m_Stats;
};