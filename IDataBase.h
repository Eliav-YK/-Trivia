#pragma once
#include <ctime>
#include "sqlite3.h"
#include <list>
#include <vector>
#include "AllStructs.h"
#include "LoggedUser.h"
#include <stdexcept>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <utility>
#include <algorithm>
#include <thread>
#include <chrono>
#include <random>
#include <mutex>

#define DATA_BASE_NAME "TriviaDB.sqlite"
#define SUCSSES 0
#define FAILLURE 1
class IDataBase
{
public:
	virtual bool open() = 0;
	virtual bool close() = 0;
	virtual int doesUserExists(std::string& username) = 0;
	virtual int doesPasswordMatch(std::string& password, std::string& username) = 0;
	virtual int addNewUser(std::string& username, std::string& mail, std::string& passcode) = 0;


protected:
	sqlite3* db = nullptr;
};
class sqliteDataBase : public IDataBase
{
	static std::mutex db_mutex;
public:
	sqliteDataBase();
	~sqliteDataBase();
	virtual bool open()override;
	virtual bool close()override;
	virtual int doesUserExists(std::string& username)override;
	virtual int doesPasswordMatch(std::string& password, std::string& username)override;
	virtual int addNewUser(std::string& username, std::string& mail, std::string& passcode)override;
	std::list<Question> getQuestions(int amount);
	float getplayeravargeAnswerTime(std::string name);
	int getnumOfTotalAnswers(std::string name);
	int getNumOfPlayerGame(std::string name);
	int getPlayersScore(std::string name);
	std::vector<LoggedUser> getHighScores();
	int submitgamestats(const GameData& data, const LoggedUser& user);
	Question getQuestionByTextWithAnswers(const std::string& questionText);
};