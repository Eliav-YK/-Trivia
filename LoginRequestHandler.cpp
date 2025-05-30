#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"

LoginRequestHandler::LoginRequestHandler(LoginManager* loginManager, RequestHandlerFactory* handlerFactory)
    : m_loginManager(loginManager), m_handlerFactory(*handlerFactory)
{
}


bool LoginRequestHandler::isRequestRelevant(RequestInfo& requestInformation)
{
    return requestInformation.id == REQUEST_LOGIN || requestInformation.id == REQUEST_SIGNUP;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo& requestInformation)
{
    switch (requestInformation.id)
    {
    case REQUEST_LOGIN:
        return login(requestInformation);
    case REQUEST_SIGNUP:
        return signinUp(requestInformation);
    case REQUEST_LOGOUT:
        return signout(requestInformation); 
    default:
        return { "", nullptr, "" };
    }
}

RequestResult LoginRequestHandler::login(RequestInfo requestInfo)
{
    Request baseRequest{ requestInfo.id, requestInfo.recivalTime, std::string(requestInfo.buffer.begin(), requestInfo.buffer.end()) };
    LoginRequest loginReq = JsonRequestPacketDeserializer::deserializeLoginRequest(baseRequest);

    int result = m_handlerFactory.getLoginManager().login(loginReq.username, loginReq.password);

    IRequestHandler* nextHandler = (IRequestHandler*)m_handlerFactory.createMenuRequestHandler(loginReq.username);
    std::vector<unsigned char> buffer;

    if (result == SUCCESS)
    {
        LoginResponse response("login: success", nextHandler, loginReq.username, RESPOND_LOGIN);
        buffer = JsonResponsePacketSerializer::serializeResponse(response);
    }
    else
    {
        LoginResponse response("Login failed", this, loginReq.username, FAILURE);
        buffer = JsonResponsePacketSerializer::serializeResponse(response);
        nextHandler = this;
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
    IRequestHandler* nextHandler = (IRequestHandler*)m_handlerFactory.createMenuRequestHandler(signupReq.username);
    std::string message = result == SUCCESS ? "signup: success" : "signup: failed";
    SignUpResponse response(message, nextHandler, signupReq.username, result);
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response);

    return {
        std::string(buffer.begin(), buffer.end()),
        nextHandler,
        signupReq.username
    };
}

RequestResult LoginRequestHandler::signout(RequestInfo requestInfo)
{
    Request baseRequest{ requestInfo.id, requestInfo.recivalTime, std::string(requestInfo.buffer.begin(), requestInfo.buffer.end()) };
    SignoutRequest req = JsonRequestPacketDeserializer::deserializeSignoutRequest(baseRequest);

    int result = m_handlerFactory.getLoginManager().logout(req.username);

    Response response;
    response.response = (result == SUCSSES) ? "signout: success" : "signout: fail";

    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(response);

    return {
        std::string(buffer.begin(), buffer.end()),
        nullptr,
        req.username
    };
}