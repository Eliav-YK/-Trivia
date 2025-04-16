#include "IRequestHandler.h"
#include <iostream>
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

bool LoginRequestHandller::isRequestRelevant(const Request& req)
{
    return req.id == RESPOND_LOGIN; 
}

RequestResult* LoginRequestHandller::handleRequest(const Request& req)
{
    LoginRequest loginReq = JsonRequestPacketDeserializer::deserializeLoginRequest(req);

    std::cout << "Handling login for: " << loginReq.username << std::endl;

    bool success = (loginReq.username == "admin" && loginReq.password == "1234");

    unsigned int status = success ? SUCCESS : FAILURE;

    LoginResponse loginResponse("", this, loginReq.username, status);

    std::vector<unsigned char> responseBuffer = JsonResponsePacketSerializer::serializeResponse(loginResponse);

    return new LoginResponse(std::string(responseBuffer.begin(), responseBuffer.end()), this, loginReq.username, status);
}
