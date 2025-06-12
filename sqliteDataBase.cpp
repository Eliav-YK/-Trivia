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
            question TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS Answers (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            question_id INTEGER NOT NULL,
            answer TEXT NOT NULL,
            is_correct INTEGER NOT NULL CHECK(is_correct IN (0, 1)),
            FOREIGN KEY(question_id) REFERENCES Questions(id)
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

    const char* insertDataSQL = R"(
        INSERT INTO Questions (question) VALUES
        ('What is the capital of France?'),
        ('Which planet is known as the Red Planet?'),
        ('What is 2 + 2?'),
        ('What is the largest mammal?'),
        ('Who wrote "Hamlet"?'),
        ('What is the speed of light?'),
        ('Which ocean is the largest?'),
        ('How many continents are there?'),
        ('Who painted the Mona Lisa?'),
        ('What is the chemical symbol for water?');

        INSERT INTO Answers (question_id, answer, is_correct) VALUES
        (1, 'Paris', 1), (1, 'London', 0), (1, 'Berlin', 0), (1, 'Madrid', 0),
        (2, 'Earth', 0), (2, 'Mars', 1), (2, 'Jupiter', 0), (2, 'Saturn', 0),
        (3, '3', 0), (3, '4', 1), (3, '5', 0), (3, '6', 0),
        (4, 'Elephant', 0), (4, 'Blue Whale', 1), (4, 'Giraffe', 0), (4, 'Shark', 0),
        (5, 'Charles Dickens', 0), (5, 'William Shakespeare', 1), (5, 'J.K. Rowling', 0), (5, 'Mark Twain', 0),
        (6, '299,792,458 m/s', 1), (6, '300,000 km/s', 0), (6, '150,000 km/s', 0), (6, '100,000 m/s', 0),
        (7, 'Atlantic', 0), (7, 'Indian', 0), (7, 'Pacific', 1), (7, 'Arctic', 0),
        (8, '5', 0), (8, '6', 0), (8, '7', 1), (8, '8', 0),
        (9, 'Vincent van Gogh', 0), (9, 'Pablo Picasso', 0), (9, 'Leonardo da Vinci', 1), (9, 'Claude Monet', 0),
        (10, 'H2O', 1), (10, 'CO2', 0), (10, 'O2', 0), (10, 'N2', 0);
    )";

    exit = sqlite3_exec(db, insertDataSQL, nullptr, nullptr, &errMsg);
    if (exit != SQLITE_OK)
    {
        std::string error = errMsg;
        sqlite3_free(errMsg);
        throw std::runtime_error("Failed to insert sample questions and answers: " + error);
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
    const char* sqlQuestions = "SELECT id, question FROM Questions ORDER BY RANDOM() LIMIT ?;";
    sqlite3_stmt* stmtQ;

    if (sqlite3_prepare_v2(db, sqlQuestions, -1, &stmtQ, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("Failed to prepare getQuestions: " + std::string(sqlite3_errmsg(db)));
    }

    if (sqlite3_bind_int(stmtQ, 1, amount) != SQLITE_OK)
    {
        sqlite3_finalize(stmtQ);
        throw std::runtime_error("Failed to bind amount: " + std::string(sqlite3_errmsg(db)));
    }

    while (sqlite3_step(stmtQ) == SQLITE_ROW)
    {
        int questionId = sqlite3_column_int(stmtQ, 0);
        std::string questionText = reinterpret_cast<const char*>(sqlite3_column_text(stmtQ, 1));

        const char* sqlAnswers = "SELECT answer, is_correct FROM Answers WHERE question_id = ?;";
        sqlite3_stmt* stmtA;
        if (sqlite3_prepare_v2(db, sqlAnswers, -1, &stmtA, nullptr) != SQLITE_OK)
        {
            sqlite3_finalize(stmtQ);
            throw std::runtime_error("Failed to prepare getAnswers: " + std::string(sqlite3_errmsg(db)));
        }

        if (sqlite3_bind_int(stmtA, 1, questionId) != SQLITE_OK)
        {
            sqlite3_finalize(stmtA);
            sqlite3_finalize(stmtQ);
            throw std::runtime_error("Failed to bind question ID: " + std::string(sqlite3_errmsg(db)));
        }

        std::vector<std::string> answers;
        unsigned int correctIndex = 0;
        int index = 0;

        while (sqlite3_step(stmtA) == SQLITE_ROW)
        {
            std::string ans = reinterpret_cast<const char*>(sqlite3_column_text(stmtA, 0));
            bool isCorrect = sqlite3_column_int(stmtA, 1) == 1;
            answers.push_back(ans);
            if (isCorrect)
                correctIndex = index;
            ++index;
        }

        sqlite3_finalize(stmtA);

        questions.emplace_back(questionText, answers, correctIndex);
    }

    sqlite3_finalize(stmtQ);
    return questions;
}

// Everything below here is unchanged from your original code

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
