#pragma once
#include "IDataBase.h"
#include <vector>
#include <iostream>
class LoginManager
{
private:
	IDataBase* m_DataBase;
	std::vector<LoggedUser> m_loggedUsers;
public:
	LoginManager(IDataBase* db);
	int SiginUp(std::string& name, std::string& passcode, std::string& mail);

	int login(std::string& name, std::string& passcode);
	int logout(std::string& name);
};