#pragma once

#include "StatisticsManager.h"
#include "IRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
class RequestHandlerFactory;

class MenuRequestHandler : public IRequestHandler
{
public:
    MenuRequestHandler(LoggedUser User, RequestHandlerFactory* handlerFactory);

    bool isRequestRelevant(RequestInfo& requestInfo) override;
    RequestResult handleRequest(RequestInfo& requestInfo) override;

private:
    LoggedUser m_username;
    RequestHandlerFactory* m_handlerFactory;
    StatisticsManager m_Stats;

    RequestResult createRoom(RequestInfo& requestInfo);
    RequestResult getRooms(RequestInfo& requestInfo);
    RequestResult getPlayersInRoom(RequestInfo& requestInfo);
    RequestResult joinRoom(RequestInfo& requestInfo);
    RequestResult getStatistics(RequestInfo& requestInfo);
    RequestResult getTopPlayers(RequestInfo& requestInfo);
	RequestResult signout(RequestInfo& requestInfo);

};