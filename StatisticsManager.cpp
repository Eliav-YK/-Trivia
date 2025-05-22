#include "StatisticsManager.h"
std::vector<std::string> StatisticsManager::getHighScores()
{
    std::vector<LoggedUser> highScores = this->m_dataBase.getHighScores();
    std::vector<std::string> usernames;

    for (auto it = highScores.begin(); it != highScores.end(); ++it) 
    {
        std::string username = it->getUserName();
        if (this->m_dataBase.doesUserExists(username))
        {
            usernames.push_back(username); 
        }
        else
        {
            throw std::runtime_error("Weird, User not found in the DB? Is the logged vector bugged?");
        }
    }

    return usernames;
}

std::vector<std::string> StatisticsManager::getUserStatstics(std::string username)
{
    if (!this->m_dataBase.doesUserExists(username))
    {
        throw std::runtime_error("User '" + username + "' not found in the database.");
    }

    float avgTime = this->m_dataBase.getplayeravargeAnswerTime(username);
    int accuracy = this->m_dataBase.getPlayersScore(username);

    std::vector<std::string> stats;
    stats.push_back("Average Answer Time: " + std::to_string(avgTime));
    stats.push_back("Accuracy: " + std::to_string(accuracy) + "%");

    return stats;
}
