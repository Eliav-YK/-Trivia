#pragma once
#include <ctime>
#include <vector>
#include "AllStructs.h"
class IRequestHandler
{
public:

	virtual bool isRequestRelevant(const Request& req) = 0;
	virtual RequestResult* handleRequest(const Request& req) = 0;

};
class LoginRequestHandller : public IRequestHandler
{
	virtual bool isRequestRelevant(const Request& req);
	virtual RequestResult* handleRequest(const Request& req);
};