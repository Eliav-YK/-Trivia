#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "AllStructs.h"
#include <iostream>
#include "RequestHandlerFactory.h"
#include "JsonResponsePacketSerializer.h"
#include <WinSock2.h>
#include <thread>
#include <mutex>
#pragma comment (lib, "ws2_32.lib")
#define PORT 5050
#define WINVERSION MAKEWORD(2, 2);
class Communicator
{
private:
	std::map<SOCKET, IRequestHandler*> m_clients;
	RequestHandlerFactory m_handlerFactory;

public:
	void bindAndListen();
	void handleRequests();
	Communicator();
	void startThreadForNewClient(const SOCKET& user);

};
