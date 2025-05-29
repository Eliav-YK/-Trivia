#include "Server.h"
#include <iostream>
#include <WS2tcpip.h>
#pragma comment (lib, "ws2_32.lib")

int main()
{
	sqliteDataBase* db = new sqliteDataBase();
	Server server = Server(db);

	server.start();

	system("pause");
	return 0;
}