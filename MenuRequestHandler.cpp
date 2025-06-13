#include "MenuRequestHandler.h"
#include "RequestHandlerFactory.h" 
#include "IRequestHandler.h"
MenuRequestHandler::MenuRequestHandler(LoggedUser User, RequestHandlerFactory* handlerFactory)
    : m_username(User), m_handlerFactory(handlerFactory)
{}

bool MenuRequestHandler::isRequestRelevant(RequestInfo& requestInfo)
{
    return requestInfo.id == REQUEST_CREATE_ROOM ||
           requestInfo.id == REQUEST_GET_ROOMS ||
           requestInfo.id == REQUEST_GET_PLAYERS_IN_ROOM ||
           requestInfo.id == REQUEST_JOIN_ROOM ||
           requestInfo.id == REQUEST_HIGH_SCORE ||
           requestInfo.id == REQUEST_START_GAME ||
           requestInfo.id == REQUEST_LOGOUT;
}

RequestResult MenuRequestHandler::handleRequest(RequestInfo& requestInfo)
{
    switch (requestInfo.id)
    {
        case REQUEST_CREATE_ROOM: return createRoom(requestInfo);
        case REQUEST_GET_ROOMS: return getRooms(requestInfo);
        case REQUEST_GET_PLAYERS_IN_ROOM: return getPlayersInRoom(requestInfo);
        case REQUEST_JOIN_ROOM: return joinRoom(requestInfo);
        case REQUEST_HIGH_SCORE: return getStatistics(requestInfo);
        case REQUEST_HIGH_SCORES: return getTopPlayers(requestInfo);
		case REQUEST_LOGOUT: return signout(requestInfo);
        case REQUEST_START_GAME: return createRoom(requestInfo);

        default: return { "", nullptr, this->m_username.getUserName() };
    }
}

RequestResult MenuRequestHandler::createRoom(RequestInfo& requestInfo)
{
    std::cout << "[DEBUG] Entered createRoom()" << std::endl;

    CreateRoomRequest req = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(requestInfo.buffer);

    std::cout << "[DEBUG] Deserialized request - roomName: " << req.roomName
        << ", maxUsers: " << req.maxUsers
        << ", questionCount: " << req.questionCount
        << ", answerTimeout: " << req.answerTimeout << std::endl;

    RoomData data;
    data.name = req.roomName;
    data.maxplayers = req.maxUsers;
    data.NumOfQuestions = req.questionCount;
    data.timePerQuestion = req.answerTimeout;
    data.isActive = false;

    CreateRoomResponse response;

    try
    {
        std::cout << "[DEBUG] Calling createRoom..." << std::endl;
        m_handlerFactory->getRoomManager().createRoom(LoggedUser(this->m_username.getUserName()), &data);
        std::cout << "[DEBUG] Room created successfully" << std::endl;

        response.status = SUCCESS;

        int newRoomId = data.id + 1;  // assuming IDs start at 0 and autoincrement
        std::cout << "[DEBUG] Attempting to get room by ID: " << newRoomId << std::endl;

        Room& createdRoom = m_handlerFactory->getRoomManager().getRoomById(newRoomId);
        std::cout << "[DEBUG] Got room: " << createdRoom.getRoomData().name << std::endl;

        std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response);
        IRequestHandler* nextHandler = m_handlerFactory->createRoomAdminRequestHandler(m_username, createdRoom);

        std::cout << "[DEBUG] Returning new RoomAdminRequestHandler" << std::endl;

        return {
            std::string(buffer.begin(), buffer.end()),
            nextHandler,
            this->m_username.getUserName()
        };
    }
    catch (const std::exception& e)
    {
        std::cerr << "[ERROR] Exception in createRoom: " << e.what() << std::endl;
        response.status = FAILURE;
        std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response);

        return {
            std::string(buffer.begin(), buffer.end()),
            nullptr,
            this->m_username.getUserName()
        };
    }
}




RequestResult MenuRequestHandler::getRooms(RequestInfo& requestInfo)
{
    GetRoomsResponse response;
    std::vector<std::string> roomNames;

    std::vector<Room> rooms = m_handlerFactory->getRoomManager().getRooms();

    for (const Room& room : rooms)
    {
        roomNames.push_back(room.getRoomData().name);
    }

    response.rooms = rooms;

    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response);

    return {
        std::string(buffer.begin(), buffer.end()),
        this,
        this->m_username.getUserName()
    };
}


RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo& requestInfo)
{
    GetPlayersInRoomResponse res;

    try
    {
        std::vector<Room> rooms = m_handlerFactory->getRoomManager().getRooms();

        for (Room& room : rooms)
        {
            std::vector<LoggedUser> users = room.getAllUsers();

            for (const LoggedUser& user : users)
            {
                if (user.getUserName() == this->m_username.getUserName())
                {
                    for (const LoggedUser& u : users)
                    {
                        res.players.push_back(u.getUserName());
                    }
                    std::vector<unsigned char> data = JsonResponsePacketSerializer::serializeResponse(res);
                    return { std::string(data.begin(), data.end()), this, this->m_username.getUserName() };
                }
            }
        }
        res.players = {};
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error in getPlayersInRoom: " << e.what() << std::endl;
        res.players = {};
    }

    std::vector<unsigned char> data = JsonResponsePacketSerializer::serializeResponse(res);
    return { std::string(data.begin(), data.end()), this, this->m_username.getUserName() };
}


RequestResult MenuRequestHandler::joinRoom(RequestInfo& requestInfo)
{
    JoinRoomRequest req = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(requestInfo.buffer);
    JoinRoomResponse res;
    try
    {
        Room& room = m_handlerFactory->getRoomManager().getRoomById(req.roomId);
        room.addUser(this->m_username);
        res.status = SUCCESS;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error in joinRoom: " << e.what() << std::endl;
        res.status = FAILURE;
    }
    std::vector<unsigned char> data = JsonResponsePacketSerializer::serializeResponse(res);
    IRequestHandler* nextHandler = (IRequestHandler*)m_handlerFactory->createRoomMemberRequestHandler(m_username, m_handlerFactory->getRoomManager().getRoomById(req.roomId));

    return {
    std::string(data.begin(), data.end()),
    nextHandler,
    this->m_username.getUserName()
    };

}


RequestResult MenuRequestHandler::getStatistics(RequestInfo& requestInfo)
{
    try
    {
        std::vector<std::string> stats = m_Stats.getUserStatstics(this->m_username.getUserName());

        std::string highScoreValue;
        std::string statistics;

        for (const auto& stat : stats)
        {
            if (stat.find("Accuracy:") != std::string::npos)
            {
                highScoreValue = stat.substr(stat.find(":") + 2); 
            }
            else
            {
                statistics += stat + "\n";
            }
        }

        if (!statistics.empty())
            statistics.pop_back(); 

        HighScoreResponse res = { highScoreValue, statistics };

        std::vector<unsigned char> data = JsonResponsePacketSerializer::serializeResponse(res);

        return { std::string(data.begin(), data.end()), this, this->m_username.getUserName() };
    }
    catch (const std::exception& e)
    {
        std::string errorResponse = R"({"error":"Failed to get user statistics"})";
        return { errorResponse, this, this->m_username.getUserName() };
    }
}


RequestResult MenuRequestHandler::getTopPlayers(RequestInfo& requestInfo)
{
    std::vector<std::string> usernames = this->m_Stats.getHighScores();

    HighScoresListResponse res{ usernames };

    std::vector<unsigned char> data = JsonResponsePacketSerializer::serializeResponse(res);

    return { std::string(data.begin(), data.end()), this, this->m_username.getUserName() };
}
RequestResult MenuRequestHandler::signout(RequestInfo& requestInfo)
{
    Request baseRequest{ requestInfo.id, requestInfo.recivalTime, std::string(requestInfo.buffer.begin(), requestInfo.buffer.end()) };
    SignoutRequest req = JsonRequestPacketDeserializer::deserializeSignoutRequest(baseRequest);

    int result = (*m_handlerFactory).getLoginManager().logout(req.username); 

    Response response;
    response.response = (result == SUCSSES) ? "signout: success" : "signout: fail";

    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response);

    return {
        std::string(buffer.begin(), buffer.end()),
        (*m_handlerFactory).createLoginRequestHandler(),
        req.username
    };
}