#pragma once

#include "IRequestHandler.h"
#include "AllStructs.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"

class MenuRequestHandler : public IRequestHandler
{
public:
    MenuRequestHandler(const std::string& username, RequestHandlerFactory* handlerFactory);

    bool isRequestRelevant(RequestInfo& requestInfo) override;
    RequestResult handleRequest(RequestInfo& requestInfo) override;

private:
    std::string m_username;
    RequestHandlerFactory* m_handlerFactory;

    RequestResult createRoom(RequestInfo& requestInfo);
    RequestResult getRooms(RequestInfo& requestInfo);
    RequestResult getPlayersInRoom(RequestInfo& requestInfo);
    RequestResult joinRoom(RequestInfo& requestInfo);
    RequestResult getStatistics(RequestInfo& requestInfo);
    RequestResult logout(RequestInfo& requestInfo);
};