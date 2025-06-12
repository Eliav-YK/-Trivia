#include "Game.h"
Question Game::getQuestionForUser(LoggedUser User)
{
    int index = 0;
    auto it = m_players.find(User);
    GameData& data = it->second;
    for (auto i = m_questions.begin(); i != m_questions.end(); ++i)
    {
        if (i->getQuestion() == data.currentQuestion.getQuestion())
        {
            data.currentQuestion = m_questions[index];
            return m_questions[index];
        }
        index++;
    }
}
unsigned int Game::submitAnswer(const LoggedUser& user, unsigned int answerId, const int timeToAnswer)
{
    unsigned int result = 0;
    auto it = m_players.find(user);
    GameData& data = it->second;
    if (data.currentQuestion.getCorrectAnswerId() == answerId)
    {
        data.correctAnswerCount++;
        result++;
    }
    else
    {
        data.WrongAnswerCount++;
    }
    int totalQuestionAnswerd = data.WrongAnswerCount + data.correctAnswerCount;
    int totaltime = data.AverangeAnswerTime * totalQuestionAnswerd + timeToAnswer; // will give u the old total time
    data.AverangeAnswerTime = totaltime / totalQuestionAnswerd;
    return result;
}

void Game::removePlayer(const LoggedUser& user)
{
    for (auto i = m_players.begin(); i != m_players.end(); i++)
    {
        if ((*i).first.getUserName() == user.getUserName())
        {
            m_players.erase(i);
            return;
        }
    }
}
void Game::submitGameToDB(GameData data)
{
    sqliteDataBase db;
    db.submitgamestats(data);
}
Game::Game(int gameid, std::vector<Question> Questions, std::map<LoggedUser, GameData> players)
{
	this->m_gameId = gameid;
	this->m_questions = Questions;
	this->m_players = players;
}
int Game::getId()
{
    return m_gameId;
}
#include "Game.h"

std::vector<PlayerResults> Game::getPlayerResultat()
{
    std::vector<PlayerResults> allResults;

    for (const auto& pair : m_players)
    {
        const LoggedUser& user = pair.first;
        const GameData& data = pair.second;

        PlayerResults result;
        result.Username = user.getUserName();
        result.CorrectAnswersCount = data.correctAnswerCount;
        result.WrongAnswerCount = data.WrongAnswerCount; 
        result.averageAnswerTime = data.AverangeAnswerTime; 

        allResults.push_back(result);
    }

    return allResults;
}

