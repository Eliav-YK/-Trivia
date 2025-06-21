#include "Game.h"
Question Game::getQuestionForUser(LoggedUser user)
{
    GameData& data = m_players[user];

    if (data.currentQuestion.getQuestion().empty())
    {
        data.currentQuestion = m_questions[0];
    }
    else
    {
        for (size_t i = 0; i < m_questions.size(); ++i)
        {
            if (m_questions[i].getQuestion() == data.currentQuestion.getQuestion())
            {
                if (i + 1 < m_questions.size())
                {
                    data.currentQuestion = m_questions[i + 1];
                }
                else
                {
                    data.currentQuestion = m_questions[0]; 
                }
                break;
            }
        }
    }

    return m_db->getQuestionByTextWithAnswers(data.currentQuestion.getQuestion());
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
void Game::submitGameToDB()
{
    sqliteDataBase db;
    for (const auto& pair : m_players)
    {
        db.submitgamestats(pair.second, pair.first);
    }
}

Game::Game(int gameid, std::vector<Question> Questions, std::map<LoggedUser, GameData> players, sqliteDataBase* db, RoomData roomdataa)
: m_gameId(gameid), m_questions(Questions), m_players(players), m_db(db), m_metadata(roomdataa)
{}

int Game::getId()
{
    return m_gameId;
}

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
bool Game::GamedidAllPlayersFinish()
{
    for (const auto& pair : m_players)
    {
        const GameData& data = pair.second;
        if (data.correctAnswerCount + data.WrongAnswerCount < m_questions.size()) 
            return false;
    }
    return true;
}
