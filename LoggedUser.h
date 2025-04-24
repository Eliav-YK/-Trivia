#pragma once
#include <iostream>
class LoggedUser
{
private:
	std::string& m_username;
public:
	LoggedUser(std::string& name)
		: m_username(name) {}

	std::string& getUserName()
	{
		return this->m_username;
	}
};