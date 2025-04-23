#pragma once
#include <ctime>
#include <vector>
#include "AllStructs.h"
#include "LoginManager.h"
class IRequestHandler
{
public:

	virtual bool isRequestRelevant(RequestInfo& requestInfo) = 0;
	virtual RequestResult handleRequest(RequestInfo& requestInfo) = 0;
};
class RequestHandllerFactory
{
public:
	RequestHandllerFactory();
	LoginManager getLoginManager()
	{
		return m_LoginManager;
	}
private:
	LoginManager m_LoginManager;
	sqliteDataBase m_dataBase;
};
class MenuRequestHandler
{

};