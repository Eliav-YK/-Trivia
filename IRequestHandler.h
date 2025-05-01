
#pragma once
#include "LoginManager.h"
#include <string>
#include "StatisticsManager.h"
class LoginRequestHandler;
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