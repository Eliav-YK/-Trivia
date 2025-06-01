#include "RequestHandlerFactory.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"

RequestHandlerFactory::RequestHandlerFactory(sqliteDataBase* db, RoomManager& roomManager)
    : m_database(db), m_loginManager(db), m_RoomManager(roomManager), m_Stats() {}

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