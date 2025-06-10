#pragma once 
#include "AllStructs.h"
#include "LoggedUser.h"
#include "RoomManager.h"
#include "Room.h"
#include "IRequestHandler.h"
#include "LoggedUser.h"
class RequestHandlerFactory;
class RoomMemberRequestHandler : public IRequestHandler
{
	Room& m_Room;
	LoggedUser m_User;
	RoomManager& m_RoomManager;
	RequestHandlerFactory* m_RequestHandllerFactory;
public:
	bool isRequestRelevant(RequestInfo& requestInfo) override;
	RequestResult handleRequest(RequestInfo& requestInfo) override;
	RequestResult leaveRoom(RequestInfo Requestinfo);
	RequestResult getRoomState(RequestInfo Requestinfo);
	RoomMemberRequestHandler(RoomManager& roomManager, RequestHandlerFactory* factory, Room& room, LoggedUser user);


};