#pragma once 
#include "AllStructs.h"
#include "LoggedUser.h"
#include "RoomManager.h"
#include "Room.h"
#include "IRequestHandler.h"
#include "LoggedUser.h"
class RequestHandlerFactory;

class RoomAdminRequestHandller : public IRequestHandler
{
	Room& m_Room;
	LoggedUser m_User;
	RoomManager& m_RoomManager;
	RequestHandlerFactory* m_RequestHandllerFactory;
public:
	virtual bool isRequestRelevant(RequestInfo& requestInfo)override;
	virtual RequestResult handleRequest(RequestInfo& requestInfo)override;

	RequestResult closeRoom(RequestInfo Requestinfo);
	RequestResult StartGame(RequestInfo Requestinfo);
	RequestResult getRoomState(RequestInfo Requestinfo);

	RoomAdminRequestHandller(Room& room, LoggedUser user, RoomManager& roomManager, RequestHandlerFactory* requestHandlerFactory);
};