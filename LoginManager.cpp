#include "LoginManager.h"

LoginRequestHandler::LoginRequestHandler()
{

}

bool LoginRequestHandler::isRequestRelevant(RequestInfo& requestInformation)
{
	return requestInformation.id == LOGIN_CODE || requestInformation.id == SIGNUP_CODE; 
}
RequestResult LoginRequestHandler::handleRequest(RequestInfo& requestInformation)
{
    if (!isRequestRelevant(requestInformation))
    {
        ErrorResponse err("Request not relevant", this, "", "The request is not allowed at this stage"); 
        std::vector <unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(err);
        std::string str(buffer.begin(), buffer.end()); 
        return { str, this, "" }; 
    }
    switch (requestInformation.id)
    {
    case LOGIN_CODE: 
        return login(requestInformation); 
    case SIGNUP_CODE: 
        return signinUp(requestInformation);  
    }
}
RequestResult LoginRequestHandler::login(RequestInfo& requestInfo)
{
    Request baseRequest{ requestInfo.id, requestInfo.recivalTime, std::string(requestInfo.buffer.begin(), requestInfo.buffer.end()) };
    LoginRequest loginReq = JsonRequestPacketDeserializer::deserializeLoginRequest(baseRequest);
    LoginResponse response("Login successful", this, loginReq.username, SUCCESS); 
    std::vector <unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response); 
    std::string str(buffer.begin(), buffer.end());
    return { str, this, loginReq.username };
}

RequestResult LoginRequestHandler::signinUp(RequestInfo& requestInfo)
{
    Request baseRequest{ requestInfo.id, requestInfo.recivalTime, std::string(requestInfo.buffer.begin(), requestInfo.buffer.end()) };
    SignupRequest signupReq = JsonRequestPacketDeserializer::deserializeSignupRequest(baseRequest);
    SignUpResponse response("Signup successful", this, signupReq.username, SUCCESS); 
    std::vector <unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response); 
    std::string str(buffer.begin(), buffer.end()); 
    return { str, this, signupReq.username }; 
}