#pragma once

#include "LoginManager.h"
#include <string>

class LoginRequestHandler;
class MenuRequestHandler;

class RequestHandlerFactory
{
public:
    RequestHandlerFactory();

    LoginRequestHandler* createLoginRequestHandler();
    MenuRequestHandler* createMenuRequestHandler(const std::string& username);

    LoginManager& getLoginManager();

private:
    LoginManager m_loginManager;
};