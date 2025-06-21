#include "GameRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

GameRequestHandler::GameRequestHandler(RequestHandlerFactory& handlerFactory, GameManager& gameManager, Game& game, LoggedUser& user, sqliteDataBase* db)
    : m_handlerFactory(handlerFactory), m_user(user), m_game(game), m_gameManager(gameManager), m_db(db)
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

    if (this->m_handlerFactory.getRoomManager().getRoomById(m_game.getId() + 1).getAllUsers().size() == 1)
    {
        m_handlerFactory.getGameManager().deleteGame(m_game.getId());
        m_handlerFactory.getRoomManager().deleteRoom(m_handlerFactory.getRoomManager().getRoomById(m_game.getId() + 1).getRoomData().name);
    }
    else
    {
        this->m_handlerFactory.getRoomManager().deleteUserFromRoom(m_user.getUserName());
        m_game.removePlayer(m_user);
    }
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(LeaveRoomResponse{ "back_to_menu: success" });
    RequestResult result;
    result.response = std::string(buffer.begin(), buffer.end());
    result.requestHandler = m_handlerFactory.createMenuRequestHandler(m_user.getUserName());
    result.username = m_user.getUserName();
    return result;


}
RequestResult GameRequestHandler::GetQuestionRequest(RequestInfo& requestInfo)
{
    if (m_game.m_metadata.NumOfQuestions == this->questionindex)
    {
        GetQuestionResponse doneResponse;
        doneResponse.status = 1;
        doneResponse.question = "";
        doneResponse.answers = {};
        std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(doneResponse);
        std::cout << "[DEBUG] Game finished, serialized response size: " << buffer.size() << std::endl;

        RequestResult result;
        result.response = std::string(buffer.begin(), buffer.end());
        result.requestHandler = this;
        result.username = m_user.getUserName();
        return result;
    }




    std::cout << "[DEBUG] GetQuestionRequest called for user: " << m_user.getUserName() << std::endl;

    unsigned int status = 1;
    
    

    Question A = m_game.getQuestionForUser(m_user);
    std::map<unsigned int, std::string> answers = A.getPossibleAnswers();

    std::cout << "[DEBUG] Answers received:" << std::endl;
    for (const auto& pair : answers)
    {
        std::cout << "[DEBUG] Answer " << pair.first << ": " << pair.second << std::endl;
    }

    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(GetQuestionResponse{ status, A.getQuestion(), answers});
    std::cout << "[DEBUG] Serialized response size: " << buffer.size() << std::endl;
    this->questionindex++;
    RequestResult result;
    result.response = std::string(buffer.begin(), buffer.end());
    result.requestHandler = this;
    result.username = m_user.getUserName();

    std::cout << "[DEBUG] RequestResult created for user: " << result.username << std::endl;

    return result;
}

RequestResult GameRequestHandler::SubmitAnswerRequest(RequestInfo& requestInfo)
{
    SubmitAnswerReq req = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(requestInfo.buffer);

    m_game.submitAnswer(this->m_user,req.answer_id,req.time_to_answer);
    RequestResult result;
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(SubmitAnswerResponse{ 1 });
    result.response = std::string(buffer.begin(), buffer.end());
    result.requestHandler = this;
    result.username = m_user.getUserName();
    return result;
}
RequestResult GameRequestHandler::GetGameResultRequest(RequestInfo& requestInfo)
{
    while (!m_game.GamedidAllPlayersFinish())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::vector<PlayerResults> results = m_game.getPlayerResultat();
    std::vector<unsigned char> buffer = JsonResponsePacketSerializer::serializeResponse(GetGameResultsResponse{ 1, results });

    RequestResult result;
    result.response = std::string(buffer.begin(), buffer.end());
    result.requestHandler = this;
    result.username = m_user.getUserName();
    m_game.submitGameToDB();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    return result;
}

