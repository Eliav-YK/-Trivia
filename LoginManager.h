#pragma once
#include "IDataBase.h"
#include "LoginManager.h"
#include "AllStructs.h"
#include <vector>
#include <iostream>
#include "LoggedUser.h"
class LoginManager
{
private:
	IDataBase* m_DataBase;
	std::vector<LoggedUser> m_loggedUsers;
public:
	LoginManager();
	int SiginUp(std::string& name, std::string& passcode, std::string& mail);

	int login(std::string& name, std::string& passcode);
	int logout(std::string& name);
};