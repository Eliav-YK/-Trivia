#include "Communicator.h"
#define BUFFER_SIZE 500

void Communicator::bindAndListen()
{

	WSADATA wsData;
	WORD ver = WINVERSION;
	int ws = WSAStartup(ver, &wsData);

	if (ws != 0)
	{
		std::cout << "Can't initialize winsock." << std::endl;
	}

	else
	{
		handleRequests();
	}
}	

std::thread Communicator::startThreadForNewClient(const SOCKET& user)
{
	return std::thread([this, user]() {
		std::cout << "Thread started for client: " << user << std::endl;

		char buffer[1024];
		while (true)
		{
			int bytesReceived = recv(user, buffer, sizeof(buffer), 0);
			if (bytesReceived <= 0)
			{
				std::cout << "Client disconnected: " << user << std::endl;
				closesocket(user);
				break;
			}

			std::cout << "Received from client " << user << ": " << std::string(buffer, bytesReceived) << std::endl;

			try
			{
				// Deserialize received bytes to Request
				std::vector<unsigned char> data(buffer, buffer + bytesReceived);
				Request req = JsonRequestPacketDeserializer::deserializeRequest(data);

				if (req.id == RESPOND_LOGIN) // Assuming 1 is the LOGIN ID
				{
					// Deserialize login request
					LoginRequest login = JsonRequestPacketDeserializer::deserializeLoginRequest(req);

					// Create dummy LoginResponse with SUCCESS
					LoginResponse response("Status: 1", nullptr, login.username, SUCCESS);

					// Serialize the response and send it back
					std::vector<unsigned char> serialized = JsonResponsePacketSerializer::serializeResponse(response);
					send(user, reinterpret_cast<const char*>(serialized.data()), serialized.size(), 0);
				}
				else
				{
					// Handle unknown request ID
					std::string msg = "Unknown request type.";
					ErrorResponse err(msg, nullptr, "", msg);
					std::vector<unsigned char> serialized = JsonResponsePacketSerializer::serializeResponse(err);
					send(user, reinterpret_cast<const char*>(serialized.data()), serialized.size(), 0);
				}
			}
			catch (const std::exception& e)
			{
				std::string msg = std::string("Error processing request: ") + e.what();
				ErrorResponse err(msg, nullptr, "", msg);
				std::vector<unsigned char> serialized = JsonResponsePacketSerializer::serializeResponse(err);
				send(user, reinterpret_cast<const char*>(serialized.data()), serialized.size(), 0);
			}
		}
		});
}
void Communicator::handleRequests() {
	SOCKET listener = socket(AF_INET, SOCK_STREAM, NULL);

	if (listener == INVALID_SOCKET) {
		std::cout << "Error creating socket." << std::endl;
		return;
	}
	std::cout << "waiting for user!" << std::endl;

	sockaddr_in hint;
	hint.sin_family = AF_INET;
	hint.sin_port = htons(PORT);
	hint.sin_addr.S_un.S_addr = INADDR_ANY;

	bind(listener, (sockaddr*)&hint, sizeof(hint));
	listen(listener, SOMAXCONN);

	sockaddr_in client;
	int clientSize = sizeof(client);
	SOCKET cSock;

	while (true)
	{
		cSock = accept(listener, (sockaddr*)&client, &clientSize);
		if (cSock == INVALID_SOCKET) {
			std::cout << "Error accepting client." << std::endl;
			continue;
		}

		// Properly bind the instance of the Communicator to the member function
		std::thread(&Communicator::startThreadForNewClient, this, cSock).detach();  // Use 'this' to bind the method
	}

	closesocket(listener);
}
Communicator::Communicator()
{

}