#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "AllStructs.h"
#include <iostream>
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
	//RequestHandlerFactory m_handlerFactory;
	JsonResponsePacketSerializer m_serializer;
	JsonRequestPacketDeserializer m_deserializer;

public:
	void bindAndListen();
	void handleRequests();
	void startThreadForNewClient(const SOCKET& user);

	Communicator();
	std::thread startThreadForNewClient(const SOCKET& user);

};