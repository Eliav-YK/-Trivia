#include "Communicator.h"
#include "IRequestHandler.h"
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

            std::vector<unsigned char> data(buffer, buffer + bytesReceived);

            try
            {
                // Deserialize the incoming request
                Request req = JsonRequestPacketDeserializer::deserializeRequest(data);

                // Create an instance of the login handler
                LoginRequestHandller loginHandler;

                // Check if the request is relevant
                if (loginHandler.isRequestRelevant(req))
                {
                    RequestResult* result = loginHandler.handleRequest(req);

                    // Send the response
                    send(user, result->response.c_str(), result->response.size(), 0);

                    delete result;
                }
                else
                {
                    std::string msg = "Unknown request type.";
                    ErrorResponse err(msg, nullptr, "", msg);
                    std::vector<unsigned char> serialized = JsonResponsePacketSerializer::serializeResponse(err);
                    send(user, reinterpret_cast<const char*>(serialized.data()), serialized.size(), 0);
                }
            }
            catch (const std::exception& e)
            {
                std::string msg = std::string("Error: ") + e.what();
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