#pragma once
#include "AllStructs.h"
#include <iostream>
#include <vector>
class JsonResponsePacketSerializer
{
public:

	static std::vector<unsigned char> serializeResponse(const LoginResponse& response);

	static std::vector<unsigned char> serializeResponse(const SignUpResponse& SignUp);

	static std::vector<unsigned char> serializeResponse(ErrorResponse& Error);
};
