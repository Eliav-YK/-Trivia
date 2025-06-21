#pragma once
#include <iostream>
#include "AllStructs.h"
#include "Game.h"
#include <vector>
#include "IDataBase.h"

class GameManager
{
private:
	int m_nextGameId = 0;
	sqliteDataBase* m_database;
	std::vector<Game> m_games;
public:
	GameManager(sqliteDataBase* db);
	Game& CreateRoom(Room room);
	void deleteGame(int GameId);
	Game& getGame(int GameId);
	int getNextGameId() { return m_nextGameId; }
};

