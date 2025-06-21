#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"
#include "GameManager.h"
#include "Game.h"
#include "IDataBase.h"
#include <thread>     
#include <chrono>      

class GameRequestHandler : public IRequestHandler
{
public:
    GameRequestHandler(RequestHandlerFactory& handlerFactory, GameManager& gameManager, Game& game, LoggedUser& user,sqliteDataBase* db); 
    bool isRequestRelevant(RequestInfo& requestInfo) override;
    RequestResult handleRequest(RequestInfo& requestInfo) override;

private:
    Game& m_game; 
    LoggedUser m_user; 
    GameManager& m_gameManager; 
    RequestHandlerFactory& m_handlerFactory;
    sqliteDataBase* m_db;
    int questionindex = 0;
    RequestResult LeaveGameRequest(RequestInfo& requestInfo);
    RequestResult GetQuestionRequest(RequestInfo& requestInfo);
    RequestResult SubmitAnswerRequest(RequestInfo& requestInfo);
    RequestResult GetGameResultRequest(RequestInfo& requestInfo);
};
