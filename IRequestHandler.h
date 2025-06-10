#pragma once
#include <ctime>
#include <vector>
#include "AllStructs.h"
#include "LoginManager.h"
struct RequestResult;
class IRequestHandler
{
public:
    virtual bool isRequestRelevant(RequestInfo& requestInfo) = 0;
    virtual RequestResult handleRequest(RequestInfo& requestInfo) = 0;
    virtual ~IRequestHandler() = default;
};