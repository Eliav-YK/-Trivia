#pragma once
#include <ctime>
#include "sqlite3.h"
#include <vector>
#include "AllStructs.h"
#define DATA_BASE_NAME "TriviaDB.sqlite"
#define SUCSSES 1
#define FAILLURE 0
class IDataBase
{
public:
	virtual bool open() = 0;
	virtual bool close() = 0;
	virtual int doesUserExists( std::string& username) = 0;
	virtual int doesPasswordMatch( std::string& password,  std::string& username) = 0;
	virtual int addNewUser(std::string& username, std::string& mail, std::string& passcode) = 0;


protected:
	sqlite3* db = nullptr;
};
class sqliteDataBase : public IDataBase
{
	virtual bool open()override;
	virtual bool close()override;
	virtual int doesUserExists(std::string& username)override;
	virtual int doesPasswordMatch(std::string& password, std::string& username)override;
	virtual int addNewUser(std::string& username, std::string& mail, std::string& passcode)override;
};