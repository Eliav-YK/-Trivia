#pragma once
#include "Room.h"
#include "LoggedUser.h"
#include <map>
#include "IDataBase.h"
class Game
{
private:
	int m_gameId;
	std::vector<Question> m_questions;
	std::map<LoggedUser, GameData> m_players;
	sqliteDataBase* m_db;
public:
	Question getQuestionForUser(LoggedUser user);
	unsigned int submitAnswer(const LoggedUser& user, unsigned int answerId, const int timeToAnswer);
	void removePlayer(const LoggedUser& user);
	void submitGameToDB(GameData data);
	int getId();
	RoomData m_metadata;
	std::vector<PlayerResults> getPlayerResultat();
	Game(int gameid, std::vector<Question> Questions, std::map<LoggedUser, GameData> players, sqliteDataBase* db, RoomData roomdataa);
};