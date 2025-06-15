#include "RequestHandlerFactory.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "RoomMemberRequestHandler.h"

RequestHandlerFactory::RequestHandlerFactory(sqliteDataBase* db, RoomManager& roomManager)
    : m_database(db), m_loginManager(db), m_RoomManager(roomManager), m_Stats() , m_gameManager(db){}

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
    return new LoginRequestHandler(&m_loginManager, this);
}


MenuRequestHandler* RequestHandlerFactory::createMenuRequestHandler(const std::string& username)
{
    return new MenuRequestHandler(username, this);
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
    return m_loginManager;
}

RoomManager& RequestHandlerFactory::getRoomManager()
{
	return m_RoomManager;
}

RoomMemberRequestHandler* RequestHandlerFactory::createRoomMemberRequestHandler(LoggedUser user, Room& room)
{
    return new RoomMemberRequestHandler(m_RoomManager, this, room, user);
}

RoomAdminRequestHandller* RequestHandlerFactory::createRoomAdminRequestHandler(LoggedUser user, Room& room)
{
    return new RoomAdminRequestHandller(room, user, m_RoomManager, this);
}
GameRequestHandler* RequestHandlerFactory::createGameRequestHandler(Game& game, LoggedUser& user,GameManager& gameMamangement, sqliteDataBase* db)
{
    return new GameRequestHandler(*this, gameMamangement, game, user,db);
}
sqliteDataBase* RequestHandlerFactory::getDataBase()
{
    return this->m_database;
}
GameManager& RequestHandlerFactory::getGameManager()
{
	return m_gameManager;
}
