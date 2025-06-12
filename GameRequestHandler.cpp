#include "GameRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

GameRequestHandler::GameRequestHandler(RequestHandlerFactory& handlerFactory, GameManager& gameManager, Game& game, LoggedUser user)
    : m_handlerFactory(handlerFactory), m_user(user), m_game(game), m_gameManager(gameManager)
{
}

bool GameRequestHandler::isRequestRelevant(RequestInfo& requestInfo)
{
    switch (requestInfo.id)
    {
    case REQUEST_LEAVE_ROOM:
    case REQUEST_GET_QUESTION:
    case REQUEST_SUBMIT_ANSWER:
    case REQUEST_GET_GAME_RESULTS:
        return true;
    default:
        return false;
    }
}

RequestResult GameRequestHandler::handleRequest(RequestInfo& requestInfo)
{
    switch (requestInfo.id)
    {
    case REQUEST_LEAVE_ROOM:
        return LeaveGameRequest(requestInfo);
    case REQUEST_GET_QUESTION:
        return GetQuestionRequest(requestInfo);
    case REQUEST_SUBMIT_ANSWER:
        return SubmitAnswerRequest(requestInfo);
    case REQUEST_GET_GAME_RESULTS:
        return GetGameResultRequest(requestInfo);
    default:
         return { "", nullptr, m_user.getUserName() };
    }
}
RequestResult GameRequestHandler::LeaveGameRequest(RequestInfo& requestInfo)
{
    this->m_handlerFactory.getRoomManager().deleteUserFromRoom(m_user.getUserName());
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(LeaveRoomResponse{ "success" });
    RequestResult result;
    result.response = std::string(buffer.begin(), buffer.end());
    result.requestHandler = m_handlerFactory.createMenuRequestHandler(m_user.getUserName()); 
    result.username = m_user.getUserName();
    return result;


}
/*
    unsigned int status;
	std::string question;
	std::vector<std::string> answers;
*/
RequestResult GameRequestHandler::GetQuestionRequest(RequestInfo& requestInfo)
{
    int status = 1;
    std::string question = m_game.getQuestionForUser(m_user).getQuestion();
    if (question == "")
        status = 0;
    Question A = m_game.getQuestionForUser(m_user);
    std::map <unsigned int, std::string> answers = A.getPossibleAnswers();
    
    
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(GetQuestionResponse{ 1, question ,answers });
    RequestResult result;
    result.response = std::string(buffer.begin(), buffer.end());
    result.requestHandler = m_handlerFactory.createMenuRequestHandler(m_user.getUserName());
    result.username = m_user.getUserName();
    return result;

}
RequestResult GameRequestHandler::SubmitAnswerRequest(RequestInfo& requestInfo)
{
    SubmitAnswerReq req = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(requestInfo.buffer);

    m_game.submitAnswer(this->m_user,req.answer_id,req.time_to_answer);
    RequestResult result;
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(SubmitAnswerResponse{ 1 });
    result.response = std::string(buffer.begin(), buffer.end());
    result.requestHandler = m_handlerFactory.createMenuRequestHandler(m_user.getUserName());
    result.username = m_user.getUserName();
    return result;
}
RequestResult GameRequestHandler::GetGameResultRequest(RequestInfo& requestInfo)
{
    std::vector<PlayerResults> results = m_game.getPlayerResultat();
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(GetGameResultsResponse{ 1 ,results }); 
    RequestResult result;
    result.response = std::string(buffer.begin(), buffer.end());
    result.requestHandler = m_handlerFactory.createMenuRequestHandler(m_user.getUserName());
    result.username = m_user.getUserName();
    return result;

}