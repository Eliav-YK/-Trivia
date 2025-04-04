#pragma once
#include <ctime>
#include <vector>
struct RequestResult 
{
	std::string response;
	IRequestHandler* newHandler;
}; // request result

struct RequestInfo
{
	int id;
	time_t Time;
	std::vector<std::string> Buffer;
}; // request information

class IRequestHandler
{
public:
	virtual ~IRequestHandler();
}; 

