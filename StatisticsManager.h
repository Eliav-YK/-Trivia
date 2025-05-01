#pragma once
#include "IDataBase.h"
#include <vector>
class StatisticsManager
{
private:
	sqliteDataBase m_dataBase;
public:
	std::vector<std::string> getHighScores();
	std::vector<std::string> getUserStatstics(std::string username);

};