#include "GameManager.h"

GameManager::GameManager(sqliteDataBase* db)
{
    m_database = db;
}

Game GameManager::CreateRoom(Room room)
{
    int gameId = m_nextGameId++;

    std::list<Question> questionList = m_database->getQuestions(room.getRoomData().NumOfQuestions);
    std::vector<Question> questionVector(questionList.begin(), questionList.end());
    std::map<LoggedUser, GameData> players;
    std::vector<LoggedUser> users = room.getAllUsers();
    for (const LoggedUser& user : users)
    {
        players[user] = GameData();
    }

    Game newGame(gameId, questionVector, players);
    m_games.push_back(newGame);

    return newGame;
}



void GameManager::deleteGame(int GameId)
{
    for (auto it = m_games.begin(); it != m_games.end(); ++it)
    {
        if (it->getId() == GameId)
        {
            m_games.erase(it);
            break;
        }
    }
}
