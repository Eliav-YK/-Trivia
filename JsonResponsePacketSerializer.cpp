#include "JsonResponsePacketSerializer.h"
#include "json.hpp"

using json = nlohmann::json;
// This function breaks an int into 4 bytes by shifting it
// and puts them one by one into the  buffer.
void appendIntToBuffer(std::vector<unsigned char>& buffer, unsigned int value)
{
    buffer.push_back((value >> 24) & 0xFF);
    buffer.push_back((value >> 16) & 0xFF);
    buffer.push_back((value >> 8) & 0xFF);
    buffer.push_back(value & 0xFF);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LoginResponse& response)
{
    json j;
    j["response"] = response.response;
    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_LOGIN); // Message code
    appendIntToBuffer(buffer, static_cast<unsigned int>(1 + 1 + jsonStr.size())); // status + success + json
    buffer.push_back(response.status); // Status field
    buffer.push_back(SUCCESS); // Success code
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end()); // JSON
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const SignUpResponse& response)
{
    json j;
    j["response"] = response.response;
    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_SIGNUP); // Message code
    appendIntToBuffer(buffer, static_cast<unsigned int>(1 + 1 + jsonStr.size())); // status + success + json
    buffer.push_back(response.status); // Status field
    buffer.push_back(SUCCESS); // Success code
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end()); // JSON
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(ErrorResponse& response)
{
    json j;
    j["response"] = response.response; // שדה של מחרוזת כמו "signup: success"
    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_ERROR); // Message code
    appendIntToBuffer(buffer, static_cast<unsigned int>(1 + 1 + jsonStr.size())); // status + failure + json
    buffer.push_back(FAILURE); // We use the status byte to signal failure too
    buffer.push_back(FAILURE); // Failure code
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end()); // JSON
    return buffer;
}


std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const Response& response)
{
    json j;
    j["response"] = response.response;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;

    buffer.push_back(RESPOND_SIGNOUT);
    appendIntToBuffer(buffer, static_cast<unsigned int>(1 + 1 + jsonStr.size()));
    buffer.push_back(1);
    buffer.push_back(1);
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomsResponse& response)
{
    json j;
    j["Rooms"] = response.rooms;  // Assuming response.rooms is a std::vector<std::string>
    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_GET_ROOMS);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPlayersInRoomResponse& response)
{
    json j;
    j["PlayersInRoom"] = response.players;  // Assuming response.players is a std::vector<std::string>
    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_GET_PLAYERS_IN_ROOM);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const JoinRoomResponse& response)
{
    json j;
    j["status"] = response.status;
    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_JOIN_ROOM);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CreateRoomResponse& response)
{
    json j;
    j["status"] = response.status;
    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_CREATE_ROOM);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const HighScoreResponse& response)
{
    json j;
    j["HighScores"] = response.highScores;
    j["UserStatistics"] = response.statistics;
    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_HIGH_SCORES);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const HighScoresListResponse& response)
{
    nlohmann::json j;
    j["HighScores"] = response.highScores;

    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;

    buffer.push_back(RESPOND_HIGH_SCORES); 

    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));

    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());

    return buffer;
}
