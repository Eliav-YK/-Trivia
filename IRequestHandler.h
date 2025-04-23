#pragma once
#include <ctime>
#include <vector>
#include "AllStructs.h"
#include "LoginManager.h"
class IRequestHandler
{
public:

	virtual bool isRequestRelevant(const Request& req);
	virtual RequestResult* handleRequest(const Request& req);

};
class RequestHandllerFactory
{
public:
	LoginManager& getLoginManager()
	{
		return m_LoginManager;
	}
private:
	LoginManager& m_LoginManager;
	sqliteDataBase& m_dataBase;
};