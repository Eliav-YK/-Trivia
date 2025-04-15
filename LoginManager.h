#pragma once

#include "IRequestHandler.h"
#include "string"
#include "AllStructs.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#define LOGIN_CODE 114
#define SIGNUP_CODE 115
class LoginRequestHandler : public IRequestHandler
{
public:
	LoginRequestHandler();
	
	bool isRequestRelevant(RequestInfo& requestInformation);
	RequestResult handleRequest(RequestInfo& requestInformation);
	RequestResult login(RequestInfo& requestInformation);
	RequestResult signinUp(RequestInfo& requestInformation);

	

private:
	//m_loginManager

};
