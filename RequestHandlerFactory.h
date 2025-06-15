
#pragma once
#include "RoomManager.h"
#include "AllStructs.h"
#include "LoginManager.h"
#include <string>
#include "Game.h"
#include "LoginRequestHandler.h"
#include "StatisticsManager.h"
#include "RoomMemberRequestHandler.h"
#include "RoomAdminRequestHandller.h"
#include "GameRequestHandler.h"
#include "GameManager.h"
class GameRequestHandler;
class RoomadminReuqestHandler;
class RoomMemberRequestHandler;
class MenuRequestHandler;
class RequestHandlerFactory
{
public:

    RequestHandlerFactory(sqliteDataBase* db, RoomManager& roomManager);
    LoginRequestHandler* createLoginRequestHandler();
    MenuRequestHandler* createMenuRequestHandler(const std::string& username);
    LoginManager& getLoginManager();
	RoomManager& getRoomManager();
    GameManager& getGameManager();
    sqliteDataBase* getDataBase();
    RoomMemberRequestHandler* createRoomMemberRequestHandler(LoggedUser user, Room& room);
    RoomAdminRequestHandller* createRoomAdminRequestHandler(LoggedUser user, Room& room);
    GameRequestHandler* createGameRequestHandler(Game& game, LoggedUser& user, GameManager& gameMamangement, sqliteDataBase* db);
private:
    sqliteDataBase* m_database;
    LoginManager m_loginManager;
    RoomManager m_RoomManager;
    StatisticsManager m_Stats;
    GameManager m_gameManager; 
};