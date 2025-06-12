#pragma once

#include <vector>
#include "AllStructs.h"
#include "json.hpp"
#include "Room.h"

class JsonResponsePacketSerializer
{
public:
    static std::vector<unsigned char> serializeResponse(const LoginResponse& response);
    static std::vector<unsigned char> serializeResponse(const SignUpResponse& response);
    static std::vector<unsigned char> serializeResponse(ErrorResponse& response);
    static std::vector<unsigned char> serializeResponse(const Response& response);
    static std::vector<unsigned char> serializeResponse(const GetRoomsResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetPlayersInRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const JoinRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const CreateRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const HighScoreResponse& response);
    static std::vector<unsigned char> serializeResponse(const HighScoresListResponse& response);
    static std::vector<unsigned char>serializeResponse(const CloseRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const StartGameResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetRoomStateResponse& response);
    static std::vector<unsigned char> serializeResponse(const LeaveRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const SubmitAnswerResponse& response);
    static std::vector<unsigned char> serializeResponse(const LeaveGameResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetGameResultsResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetQuestionResponse& response);
};