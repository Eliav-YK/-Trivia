#pragma once
#include "IRequestHandler.h"
#include "AllStructs.h"
#include "RequestHandlerFactory.h"
#include <iostream>
#include <WS2tcpip.h>
#include <algorithm>
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
#include <map>
#include <thread>
#pragma comment (lib, "ws2_32.lib")

#define WINVERSION MAKEWORD(2, 2);
#define PORT 5050

class Communicator
{
private:
	std::map<SOCKET, IRequestHandler*> m_clients;
	RequestHandlerFactory m_handlerFactory;

public:
	void bindAndListen();
	void handleRequests();
	void startThreadForNewClient(const SOCKET& user);
	Communicator(sqliteDataBase* db, RoomManager& roomManager);
	void handleMessage(SOCKET user, const std::string& message);
	unsigned int convertTypeToId(const std::string& type);

};