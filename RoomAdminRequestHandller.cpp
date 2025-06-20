#include "RoomAdminRequestHandller.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"
#include "IRequestHandler.h"


bool RoomAdminRequestHandller::isRequestRelevant(RequestInfo& requestInfo)
{
    return requestInfo.id == REQUEST_CLOSE_ROOM ||
        requestInfo.id == REQUEST_START_GAME ||
        requestInfo.id == REQUEST_GET_ROOM_STATE;
}

RequestResult RoomAdminRequestHandller::handleRequest(RequestInfo& requestInfo)
{
    switch (requestInfo.id)
    {
    case REQUEST_CLOSE_ROOM: return closeRoom(requestInfo);
    case REQUEST_START_GAME: return StartGame(requestInfo);
    case REQUEST_GET_ROOM_STATE: return getRoomState(requestInfo);
    default:
        return { "", nullptr, m_User.getUserName() }; // Unknown request
    }
}

RequestResult RoomAdminRequestHandller::closeRoom(RequestInfo requestInfo)
{
    CloseRoomResponse response;
    response.status = "close_room: success";
    std::vector<LoggedUser> users = m_Room.getAllUsers();
    for (const LoggedUser& user : users)
    {
        m_Room.removeUser(user);
    }

    m_RoomManager.deleteRoom(m_Room.getRoomData().name);
    std::vector<uint8_t> serializedResponse = JsonResponsePacketSerializer::serializeResponse(response);
    RequestResult result;
    result.requestHandler = m_RequestHandllerFactory->createMenuRequestHandler(m_User.getUserName());
    result.username = m_User.getUserName();
    result.response = std::string(serializedResponse.begin(), serializedResponse.end()); 
    return result;
}



RequestResult RoomAdminRequestHandller::StartGame(RequestInfo requestInfo)
{
    m_Room.activateRoom();

    Game& game = m_RequestHandllerFactory->getGameManager().CreateRoom(m_Room);


    StartGameResponse response;
    response.status = "start_game: success";

    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response);
    m_RoomManager.deleteRoom(m_Room.getRoomData().name);
    return {
        std::string(buffer.begin(), buffer.end()),
        m_RequestHandllerFactory->createGameRequestHandler(game, m_User, m_RequestHandllerFactory->getGameManager(),m_RequestHandllerFactory->getDataBase()),
        m_User.getUserName()
    };
}




RequestResult RoomAdminRequestHandller::getRoomState(RequestInfo requestInfo)
    {
    GetRoomStateResponse response;
    response.status = 1;           
    response.hasGameBegun = false; 
    response.AnswerCount = 0;      
    response.answerTimeOut = 0;    

    const auto& users = m_Room.getAllUsers();

    std::vector<std::string> usernames;
    usernames.reserve(users.size());
    for (const auto& user : users)
    {
        usernames.push_back(user.getUserName());
    }

    response.players = std::move(usernames);

    std::vector<uint8_t> serializedResponse = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult result;
    result.response = std::string(serializedResponse.begin(), serializedResponse.end());
    result.requestHandler = this;
    result.username = m_User.getUserName();

    return result;
}

RoomAdminRequestHandller::RoomAdminRequestHandller(Room& room, LoggedUser user, RoomManager& roomManager, RequestHandlerFactory* requestHandlerFactory)
    : m_Room(room),
    m_User(std::move(user)),
    m_RoomManager(roomManager),
    m_RequestHandllerFactory(requestHandlerFactory)
{}