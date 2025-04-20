#include "IDataBase.h"
#include "AllStructs.h"
bool sqliteDataBase::open()
{
    int exit = sqlite3_open("TriviaDB.sqlite", &db);
    if (exit != SQLITE_OK)
    {
        throw std::runtime_error("Failed to open DB, trying to create new one");
    }

    const char* createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS Users (
            username TEXT PRIMARY KEY,
            mail TEXT NOT NULL,
            password TEXT NOT NULL
        );
    )";

    char* errMsg = nullptr;
    exit = sqlite3_exec(db, createTableSQL, nullptr, nullptr, &errMsg);

    if (exit != SQLITE_OK)
    {
        throw std::runtime_error("Failed to create DB");
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}
bool sqliteDataBase::close()
{
    int exit = sqlite3_close(db);
    if (exit != SQLITE_OK)
    {
        throw std::runtime_error("Failed to open database");
        return false;
    }

    db = nullptr;
    return true;
}
int sqliteDataBase::doesUserExists(std::string& username)
{
    const char* sql = "SELECT COUNT(*) FROM Users WHERE username = ?;";
    sqlite3_stmt* stmt;

    // sql statment
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("Failed to prepare doesUserExists statement: " + std::string(sqlite3_errmsg(db)));
    }

    // send the username into the statment
    if (sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error("Failed to bind username in doesUserExists: " + std::string(sqlite3_errmsg(db)));
    }

    int exists = 0;

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        exists = sqlite3_column_int(stmt, 0); 
    }

    sqlite3_finalize(stmt);
    return exists;
}
int sqliteDataBase::doesPasswordMatch(std::string& password, std::string& username)
{
    if (doesUserExists(username))
    {
        throw std::runtime_error("User does not exist");
        return 0;
    }
    const char* sql = "SELECT password FROM Users WHERE username = ?;";
    sqlite3_stmt* stmt;

    // Prepare the SQL statement
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("Failed to prepare passwordmatch statement: " + std::string(sqlite3_errmsg(db)));
    }

    // enter username 
    if (sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error("Failed to input username in doesPasswordMatch: " + std::string(sqlite3_errmsg(db)));
    }

    int result = 0;

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        const unsigned char* storedPassword = sqlite3_column_text(stmt, 0);

        if (storedPassword != nullptr)
        {
            std::string dbPassword = (char*)storedPassword; 
            if (password == dbPassword)
            {
                result = SUCSSES;
            }
        }
    }
    sqlite3_finalize(stmt);
    return result;
}

int sqliteDataBase::addNewUser(std::string& username, std::string& mail, std::string& passcode)
{
    const char* sql = "INSERT INTO Users (username, mail, password) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt;

    // Prepare the SQL statement
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("Failed to prepare addNewUser statement: " + std::string(sqlite3_errmsg(db)));
    }
    // input all the parameters
    if (sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, mail.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, passcode.c_str(), -1, SQLITE_STATIC) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error("Failed to input parameters in addNewUser: " + std::string(sqlite3_errmsg(db)));
        return FAILLURE;
    }

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    // Check if the insertion was successful
    if (rc != SQLITE_DONE)
    {
        throw std::runtime_error("Failed to insert new user: " + std::string(sqlite3_errmsg(db)));
        return FAILLURE;
    }

    return SUCSSES;
}
