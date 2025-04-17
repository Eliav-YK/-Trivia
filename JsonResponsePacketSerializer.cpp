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
    j["message"] = response.message;
    std::string jsonStr = j.dump();

    std::vector<unsigned char> buffer;
    buffer.push_back(RESPOND_ERROR); // Message code
    appendIntToBuffer(buffer, static_cast<unsigned int>(1 + 1 + jsonStr.size())); // status + failure + json
    buffer.push_back(FAILURE); // We use the status byte to signal failure too
    buffer.push_back(FAILURE); // Failure code
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end()); // JSON
    return buffer;
}
