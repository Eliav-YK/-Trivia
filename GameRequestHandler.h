#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"
#include "GameManager.h"
#include "Game.h"
class GameRequestHandler : public IRequestHandler
{
public:
    GameRequestHandler(RequestHandlerFactory& handlerFactory, GameManager& gameManager, Game& game, LoggedUser& user); 
    bool isRequestRelevant(RequestInfo& requestInfo) override;
    RequestResult handleRequest(RequestInfo& requestInfo) override;

private:
    Game& m_game; 
    LoggedUser m_user; 
    GameManager& m_gameManager; 
    RequestHandlerFactory& m_handlerFactory;
    RequestResult LeaveGameRequest(RequestInfo& requestInfo);
    RequestResult GetQuestionRequest(RequestInfo& requestInfo);
    RequestResult SubmitAnswerRequest(RequestInfo& requestInfo);
    RequestResult GetGameResultRequest(RequestInfo& requestInfo);
};
