#include "JsonRequestPacketDeserializer.h"
#include "json.hpp"

using json = nlohmann::json;

// פונקציה עוזרת – המרה מ-4 בתים למספר שלם (Big Endian)
unsigned int bytesToInt(const std::vector<unsigned char>& buffer, int startIndex)
{
    return (buffer[startIndex] << 24) |
        (buffer[startIndex + 1] << 16) |
        (buffer[startIndex + 2] << 8) |
        buffer[startIndex + 3];
}

Request JsonRequestPacketDeserializer::deserializeRequest(const std::vector<unsigned char>& fullBuffer)
{
    unsigned int id = fullBuffer[0]; // קוד הודעה
    unsigned int length = bytesToInt(fullBuffer, 1); // אורך הודעה

    std::string jsonStr(fullBuffer.begin() + 5, fullBuffer.begin() + 5 + length); // JSON
    time_t now = time(nullptr);

    return Request{ id, now, jsonStr };
}

LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(const Request& request)
{
    json j = json::parse(request.buffer);

    return LoginRequest(
        request.id,
        request.recivalTime,
        request.buffer,
        j["username"].get<std::string>(),
        j["password"].get<std::string>()
    );
}

SignupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(const Request& request)
{
    json j = json::parse(request.buffer);

    return SignupRequest(
        request.id,
        request.recivalTime,
        request.buffer,
        j["username"].get<std::string>(),
        j["password"].get<std::string>(),
        j["email"].get<std::string>()
    );
}

GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(const std::vector<unsigned char>& buffer)
{
    GetPlayersInRoomRequest req;
    // Assuming no additional data needed (empty struct)
    return req;
}

JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer)
{
    JoinRoomRequest req;
    std::string jsonStr(buffer.begin(), buffer.end());
    json j = json::parse(jsonStr);
    req.roomId = j["roomId"];
    return req;
}

CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer)
{
    CreateRoomRequest req;
    std::string jsonStr(buffer.begin(), buffer.end());
    json j = json::parse(jsonStr);
    req.roomName = j["roomName"].get<std::string>();
    req.maxUsers = j["maxUsers"];
    req.questionCount = j["questionCount"];
    req.answerTimeout = j["answerTimeout"];
    return req;
}
