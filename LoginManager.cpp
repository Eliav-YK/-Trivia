#include "LoginManager.h"

LoginManager::LoginManager(IDataBase* db)
{
    m_DataBase = db;  
}

int LoginManager::SiginUp(std::string& name, std::string& passcode, std::string& mail)
{
    if (!m_DataBase)
        return FAILLURE;

    try
    {
        if (m_DataBase->doesUserExists(name))
        {
            return FAILLURE; 
        }
        m_loggedUsers.push_back(LoggedUser(name));
        return m_DataBase->addNewUser(name, mail, passcode);
        
    }
    catch (const std::exception& e)
    {
        std::cerr << "Signup error: " << e.what() << std::endl;
        return FAILLURE;
    }
}

int LoginManager::login(std::string& name, std::string& passcode)
{
    if (!m_DataBase)
        return FAILLURE;
    
    try
    {
        if (!m_DataBase->doesUserExists(name))
        {
            return FAILLURE;
        }
        for (auto it = m_loggedUsers.begin(); it != m_loggedUsers.end(); ++it) 
        {
            if (it->getUserName() == name) 
            { 
                return FAILLURE;
            }
        }
        if (m_DataBase->doesPasswordMatch(passcode, name) == SUCSSES)
        {
            LoggedUser user(name);
            m_loggedUsers.push_back(user);
            return SUCSSES;
        }

        return FAILLURE;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Login error: " << e.what() << std::endl;
        return FAILLURE;
    }
}

int LoginManager::logout(std::string& name)
{
    for (auto it = m_loggedUsers.begin(); it != m_loggedUsers.end(); ++it)
    {
        if (it->getUserName() == name)
        {
            m_loggedUsers.erase(it);
            return SUCSSES;
        }
    }

    return FAILLURE; // User wasn't logged in
}
