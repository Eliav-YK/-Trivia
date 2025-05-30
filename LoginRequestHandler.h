#pragma once

#include "IRequestHandler.h"
#include <string>
#include "AllStructs.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "LoginManager.h"
class RequestHandlerFactory;


class LoginRequestHandler : public IRequestHandler
{
public:
    LoginRequestHandler(LoginManager* loginManager, RequestHandlerFactory* handlerFactory);
    bool isRequestRelevant(RequestInfo& requestInformation);
    RequestResult handleRequest(RequestInfo& requestInformation);
    RequestResult login(RequestInfo requestInformation);
    RequestResult signinUp(RequestInfo requestInformation);

    RequestResult signout(RequestInfo requestInfo);

private:
    LoginManager* m_loginManager;
    RequestHandlerFactory& m_handlerFactory;
};
