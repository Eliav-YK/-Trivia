#include "GameManager.h"

GameManager::GameManager(sqliteDataBase* db)
{
    m_database = db;
}

Game& GameManager::CreateRoom(Room room)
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

    m_games.push_back(Game(gameId, questionVector, players,m_database, room.getRoomData()));
    return m_games.back();
}

Game& GameManager::getGame(int gameId)
{
    for (Game& game : m_games)
    {
        if (game.getId() == gameId)
        {
            return game;
        }
    }
    return m_games.back();
}


void GameManager::deleteGame(int GameId)
{
    for (auto it = m_games.begin(); it != m_games.end(); ++it)
    {
        if (it->getId() == GameId)
        {
            m_games.erase(it);
            m_nextGameId--;
            break;
        }
    }
}

