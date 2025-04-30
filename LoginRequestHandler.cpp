#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"

LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& handlerFactory)
    : m_handlerFactory(handlerFactory)
{
}

bool LoginRequestHandler::isRequestRelevant(RequestInfo& requestInformation)
{
    return requestInformation.id == LOGIN_CODE || requestInformation.id == SIGNUP_CODE;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo& requestInformation)
{
    switch (requestInformation.id)
    {
    case LOGIN_CODE:
        return login(requestInformation);
    case SIGNUP_CODE:
        return signinUp(requestInformation);
    default:
        return { "", nullptr, "" };
    }
}

RequestResult LoginRequestHandler::login(RequestInfo requestInfo)
{
    Request baseRequest{ requestInfo.id, requestInfo.recivalTime, std::string(requestInfo.buffer.begin(), requestInfo.buffer.end()) };
    LoginRequest loginReq = JsonRequestPacketDeserializer::deserializeLoginRequest(baseRequest);

    int result = m_handlerFactory.getLoginManager().login(loginReq.username, loginReq.password);

    IRequestHandler* nextHandler = this;
    std::vector<unsigned char> buffer;

    if (result == SUCCESS)
    {
        LoginResponse response("Login successful", nextHandler, loginReq.username, RESPOND_LOGIN);
        buffer = JsonResponsePacketSerializer::serializeResponse(response);
    }
    else
    {
        LoginResponse response("Login failed", this, loginReq.username, FAILURE);
        buffer = JsonResponsePacketSerializer::serializeResponse(response);
    }

    return {
        std::string(buffer.begin(), buffer.end()),
        nextHandler,
        loginReq.username
    };
}

RequestResult LoginRequestHandler::signinUp(RequestInfo requestInfo)
{
    Request baseRequest{ requestInfo.id, requestInfo.recivalTime, std::string(requestInfo.buffer.begin(), requestInfo.buffer.end()) };
    SignupRequest signupReq = JsonRequestPacketDeserializer::deserializeSignupRequest(baseRequest);

    int result = m_handlerFactory.getLoginManager().SiginUp(signupReq.username, signupReq.password, signupReq.email);

    std::string message = result == SUCCESS ? "Signup successful" : "Signup failed";
    SignUpResponse response(message, this, signupReq.username, result);
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response);

    return {
        std::string(buffer.begin(), buffer.end()),
        this,
        signupReq.username
    };
}
