#pragma once
#include <vector>
#include <ctime>
#include <string>
#include "ALLSTRUCTS.h"
#include "json.hpp"

class JsonRequestPacketDeserializer {
public:
    static Request deserializeRequest(const std::vector<unsigned char>& fullBuffer);
    static LoginRequest deserializeLoginRequest(const Request& request);
    static SignupRequest deserializeSignupRequest(const Request& request);
    static GetPlayersInRoomRequest deserializeGetPlayersInRoomRequest(const std::vector<unsigned char>& buffer);
    static JoinRoomRequest deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer);
    static CreateRoomRequest deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer);
    static SignoutRequest deserializeSignoutRequest(const Request& req);
    static SubmitAnswerRequest deserializeSubmitAnswerRequest(const std::vector<unsigned char>& buffer);
};
