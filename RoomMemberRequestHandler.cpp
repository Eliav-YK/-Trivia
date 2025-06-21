#include "RoomMemberRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"
#include "IRequestHandler.h"
bool RoomMemberRequestHandler::isRequestRelevant(RequestInfo& requestInfo)
{
    return requestInfo.id == REQUEST_CLOSE_ROOM ||
        requestInfo.id == REQUEST_START_GAME ||
        requestInfo.id == REQUEST_GET_ROOM_STATE;
}
RequestResult RoomMemberRequestHandler::handleRequest(RequestInfo& requestInfo)
{
    std::cerr << "Handller of roomMemberRequest work " << requestInfo.id << std::endl;
    switch (requestInfo.id)
    {
    case REQUEST_LEAVE_ROOM: return leaveRoom(requestInfo);
    case REQUEST_GET_PLAYERS_IN_ROOM: return getRoomState(requestInfo);
    case REQUEST_GET_ROOM_STATE: return getRoomState(requestInfo);
    default:
        std::cerr << "[ERROR] Unknown request ID in RoomMemberRequestHandler: " << requestInfo.id << std::endl;
        return RequestResult{ "{\"response\":\"error_unknown_request\"}", this, m_User.getUserName() };
    }

}
RequestResult RoomMemberRequestHandler::leaveRoom(RequestInfo requestInfo)
{
    LeaveRoomResponse response;

    try
    {
        m_RoomManager.deleteUserFromRoom(m_User.getUserName());
        response.leave_room = "success";
    }
    catch (const std::exception& e)
    {
        response.leave_room = "failure";
    }

    std::vector<uint8_t> serialized = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult result;
    result.response = std::string(serialized.begin(), serialized.end());
    result.requestHandler = m_RequestHandllerFactory->createMenuRequestHandler(m_User.getUserName());
    result.username = m_User.getUserName();

    return result;
}
RequestResult RoomMemberRequestHandler::getRoomState(RequestInfo requestInfo)
{
    GetRoomStateResponse response{};

    response.status = 1; 
    try
    {
        response.hasGameBegun = this->m_Room.getRoomData().isActive;
    }
    catch (const std::exception&)
    {
        response.hasGameBegun = false;
    }
    response.AnswerCount = 0; 
    response.answerTimeOut = 0; 

    std::vector<LoggedUser> users = m_Room.getAllUsers();
    std::vector<std::string> usernames;
    usernames.reserve(users.size());

    for (const auto& user : users)
    {
        usernames.push_back(user.getUserName());
    }

    response.players = std::move(usernames);

    std::vector<uint8_t> serializedResponse = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult result{};
    result.response = std::string(serializedResponse.begin(), serializedResponse.end());
    result.requestHandler = this;
    if(users.size() == 0 ) 
        result.requestHandler = m_RequestHandllerFactory->createMenuRequestHandler(m_User.getUserName());
    if (response.hasGameBegun)
    {
        Game& game = m_RequestHandllerFactory->getGameManager().getGame(m_RequestHandllerFactory->getGameManager().getNextGameId());
        result.requestHandler = m_RequestHandllerFactory->createGameRequestHandler(game, m_User, m_RequestHandllerFactory->getGameManager(), m_RequestHandllerFactory->getDataBase());
    }
    result.username = m_User.getUserName();

    return result;
}
RoomMemberRequestHandler::RoomMemberRequestHandler(RoomManager& roomManager, RequestHandlerFactory* factory, Room& room, LoggedUser user)
    : m_Room(room)
    , m_User(user)
    , m_RoomManager(roomManager)
    , m_RequestHandllerFactory(factory)
{}