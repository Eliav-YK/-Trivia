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
    json roomsJson = json::object();
    int roomId = 1;
    for (const Room& room : response.rooms )
    {
        RoomData rd = room.getRoomData();

        roomsJson[std::to_string(roomId)] = {
            {"Name", rd.name},
            {"Max_players", rd.maxplayers},
            {"Question_count", rd.NumOfQuestions},
            {"Question_timeout", rd.timePerQuestion},
            {"Is_Active", rd.isActive ? 1 : 0}
        };

        ++roomId;
    }

    j["response"] = "get_room_state: success";
    j["rooms"] = roomsJson;

    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_GET_ROOMS); // או הקוד המתאים לך
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());

    return buffer;
}


std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPlayersInRoomResponse& response)
{
    json j;
    j["response"] = "get_room_state: success";
    j["players"] = response.players;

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
    j["response"] = (response.status == SUCCESS) ? "join_room: success" : "join_room: fail";
    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_JOIN_ROOM);
    appendIntToBuffer(buffer, static_cast<unsigned int>(1 + 1 + jsonStr.size()));
    buffer.push_back(1);
    buffer.push_back((response.status == SUCCESS) ? 1 : 0);
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());

    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CreateRoomResponse& response)
{
    json j;
    j["response"] = (response.status == SUCCESS) ? "create_room: success" : "create_room: fail";
    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_CREATE_ROOM);
    appendIntToBuffer(buffer, static_cast<unsigned int>(1 + 1 + jsonStr.size()));
    buffer.push_back(1);
    buffer.push_back((response.status == SUCCESS) ? 1 : 0); 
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
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CloseRoomResponse& response)
{
    json j;
    j["status"] = response.status;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_CLOSE_ROOM);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const StartGameResponse& response)
{
    json j;
    j["status"] = response.status;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_START_GAME);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomStateResponse& response)
{
    json j;
    j["status"] = response.status;
    j["hasGameBegun"] = response.hasGameBegun;
    j["players"] = response.players;
    j["AnswerCount"] = response.AnswerCount;
    j["answerTimeOut"] = response.answerTimeOut;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_GET_ROOM_STATE);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveRoomResponse& response)
{
    json j;
    j["leave_room"] = response.leave_room;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_LEAVE_ROOM);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const SubmitAnswerResponse& response)
{
    json j;
    j["status"] = response.status;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_SUBMIT_ANSWER);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveGameResponse& response)
{
    json j;
    j["status"] = response.status;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_LEAVE_ROOM);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetGameResultsResponse& response)
{
    json j;
    j["status"] = response.status;

    std::vector<json> resultsJson;
    for (const PlayerResults& player : response.results)
    {
        resultsJson.push_back({
            {"Username", player.Username},
            {"CorrectAnswersCount", player.CorrectAnswersCount},
            {"WrongAnswerCount", player.WrongAnswerCount},
            {"averageAnswerTime", player.averageAnswerTime}
            });
    }

    j["results"] = resultsJson;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_GET_GAME_RESULTS);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetQuestionResponse& response)
{
    json j;
    j["status"] = response.status;
    j["question"] = response.question;
    j["answers"] = response.answers;

    std::string jsonStr = j.dump();
    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_GET_QUESTION);
    appendIntToBuffer(buffer, static_cast<unsigned int>(jsonStr.size()));
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
    return buffer;
}
