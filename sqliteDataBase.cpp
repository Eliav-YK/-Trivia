#include "IDataBase.h"
#include "AllStructs.h"
#include "sqlite3.h"
#include <stdexcept>
#include <list>
#include <vector>

sqliteDataBase::sqliteDataBase()
{
    open();
}
sqliteDataBase::~sqliteDataBase()
{
    close();
}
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

        CREATE TABLE IF NOT EXISTS Questions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            question TEXT NOT NULL,
            answer1 TEXT NOT NULL,
            answer2 TEXT NOT NULL,
            answer3 TEXT NOT NULL,
            answer4 TEXT NOT NULL,
            correctAnswerIndex INTEGER NOT NULL
        );
    )";

    char* errMsg = nullptr;
    exit = sqlite3_exec(db, createTableSQL, nullptr, nullptr, &errMsg);

    if (exit != SQLITE_OK)
    {
        std::string error = errMsg;
        sqlite3_free(errMsg);
        throw std::runtime_error("Failed to create tables: " + error);
    }

    const char* insertQuestionsSQL = R"(
        INSERT INTO Questions (question, answer1, answer2, answer3, answer4, correctAnswerIndex) 
        VALUES
        ('What is the capital of France?', 'Paris', 'London', 'Berlin', 'Madrid', 1),
        ('Which planet is known as the Red Planet?', 'Earth', 'Mars', 'Jupiter', 'Saturn', 2),
        ('What is 2 + 2?', '3', '4', '5', '6', 2),
        ('What is the largest mammal?', 'Elephant', 'Blue Whale', 'Giraffe', 'Shark', 2),
        ('Who wrote "Hamlet"?', 'Charles Dickens', 'William Shakespeare', 'J.K. Rowling', 'Mark Twain', 2),
        ('What is the speed of light?', '299,792,458 m/s', '300,000 km/s', '150,000 km/s', '100,000 m/s', 1),
        ('Which ocean is the largest?', 'Atlantic', 'Indian', 'Pacific', 'Arctic', 3),
        ('How many continents are there?', '5', '6', '7', '8', 3),
        ('Who painted the Mona Lisa?', 'Vincent van Gogh', 'Pablo Picasso', 'Leonardo da Vinci', 'Claude Monet', 3),
        ('What is the chemical symbol for water?', 'H2O', 'CO2', 'O2', 'N2', 1);
    )";

    exit = sqlite3_exec(db, insertQuestionsSQL, nullptr, nullptr, &errMsg);
    if (exit != SQLITE_OK)
    {
        std::string error = errMsg;
        sqlite3_free(errMsg);
        throw std::runtime_error("Failed to insert sample questions: " + error);
    }

    return true;
}

bool sqliteDataBase::close()
{
    int exit = sqlite3_close(db);
    if (exit != SQLITE_OK)
    {
        throw std::runtime_error("Failed to close database");
        return false;
    }

    db = nullptr;
    return true;
}

int sqliteDataBase::doesUserExists(std::string& username)
{
    const char* sql = "SELECT COUNT(*) FROM Users WHERE username = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("Failed to prepare doesUserExists statement: " + std::string(sqlite3_errmsg(db)));
    }

    if (sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error("Failed to bind username: " + std::string(sqlite3_errmsg(db)));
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
    if (!doesUserExists(username))
    {
        throw std::runtime_error("User does not exist");
    }

    const char* sql = "SELECT password FROM Users WHERE username = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("Failed to prepare doesPasswordMatch statement: " + std::string(sqlite3_errmsg(db)));
    }

    if (sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error("Failed to bind username: " + std::string(sqlite3_errmsg(db)));
    }

    int result = FAILURE;

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        const unsigned char* storedPassword = sqlite3_column_text(stmt, 0);
        if (storedPassword && password == reinterpret_cast<const char*>(storedPassword))
        {
            result = SUCSSES;
        }
    }

    sqlite3_finalize(stmt);
    return result;
}

int sqliteDataBase::addNewUser(std::string& username, std::string& mail, std::string& passcode)
{
    const char* sql = "INSERT INTO Users (username, mail, password) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("Failed to prepare addNewUser: " + std::string(sqlite3_errmsg(db)));
    }

    if (sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, mail.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, passcode.c_str(), -1, SQLITE_STATIC) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error("Failed to bind parameters in addNewUser: " + std::string(sqlite3_errmsg(db)));
    }

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE)
    {
        throw std::runtime_error("Failed to insert new user: " + std::string(sqlite3_errmsg(db)));
    }

    return SUCSSES;
}


std::list<Question> sqliteDataBase::getQuestions(int amount)
{
    std::list<Question> questions;
    const char* sql = "SELECT question, answer1, answer2, answer3, answer4, correctAnswerIndex FROM Questions ORDER BY RANDOM() LIMIT ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("Failed to prepare getQuestions: " + std::string(sqlite3_errmsg(db)));
    }

    if (sqlite3_bind_int(stmt, 1, amount) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error("Failed to bind amount: " + std::string(sqlite3_errmsg(db)));
    }

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        std::string questionText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        std::vector<std::string> answers = {
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4))
        };
        unsigned int correctIndex = sqlite3_column_int(stmt, 5);

        questions.emplace_back(questionText, answers, correctIndex);
    }

    sqlite3_finalize(stmt);
    return questions;
}

float sqliteDataBase::getplayeravargeAnswerTime(std::string name)
{
    const char* sql = "SELECT averageAnswerTime FROM Statistics WHERE username = ?;";
    sqlite3_stmt* stmt;
    float avgTime = 0.0f;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_STATIC) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            avgTime = static_cast<float>(sqlite3_column_double(stmt, 0));
        }
    }

    sqlite3_finalize(stmt);
    return avgTime;
}

int sqliteDataBase::getnumOfTotalAnswers(std::string name)
{
    const char* sql = "SELECT totalAnswers FROM Statistics WHERE username = ?;";
    sqlite3_stmt* stmt;
    int total = 0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_STATIC) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            total = sqlite3_column_int(stmt, 0);
        }
    }

    sqlite3_finalize(stmt);
    return total;
}

int sqliteDataBase::getNumOfPlayerGame(std::string name)
{
    const char* sql = "SELECT totalGames FROM Statistics WHERE username = ?;";
    sqlite3_stmt* stmt;
    int games = 0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_STATIC) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            games = sqlite3_column_int(stmt, 0);
        }
    }

    sqlite3_finalize(stmt);
    return games;
}

int sqliteDataBase::getPlayersScore(std::string name)
{
    const char* sql = "SELECT score FROM Statistics WHERE username = ?;";
    sqlite3_stmt* stmt;
    int score = 0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_STATIC) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            score = sqlite3_column_int(stmt, 0);
        }
    }

    sqlite3_finalize(stmt);
    return score;
}

std::vector<LoggedUser> sqliteDataBase::getHighScores()
{
    const char* sql = R"(
        SELECT username 
        FROM Statistics
        ORDER BY (averageAnswerTime + correctAnswers) DESC
        LIMIT 5;
    )";

    sqlite3_stmt* stmt;
    std::vector<LoggedUser> topPlayers;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            const char* username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            if (username)
            {
                topPlayers.emplace_back(std::string(username));
            }
        }
    }

    sqlite3_finalize(stmt);
    return topPlayers;
}
