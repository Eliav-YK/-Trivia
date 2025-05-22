#pragma once
#include "Question.h"
#include "Room.h"
#include "LoggedUser.h"
class Game
{
private:

	std::vector<Question> m_questions;
	std::map<LoggedUser, GameData> m_players;
public:
	void getQuestionForUser(LoggedUser User);
	void submitAnswer();
	void removePlayer();
};