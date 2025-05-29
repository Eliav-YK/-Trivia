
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

    RequestHandlerFactory(sqliteDataBase* db);
    LoginRequestHandler* createLoginRequestHandler();
    MenuRequestHandler* createMenuRequestHandler(const std::string& username);
    LoginManager& getLoginManager();

private:
    IDataBase* m_database;
    LoginManager m_loginManager;
    RoomManager m_RoomManager;
    StatisticsManager m_Stats;
};