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
        CREATE TABLE IF NOT EXISTS Questions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            question TEXT NOT NULL,
            correctAnswerIndex INTEGER NOT NULL
        );

        CREATE TABLE IF NOT EXISTS Answers (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            question_id INTEGER NOT NULL,
            answerIndex INTEGER NOT NULL, -- 0 to 3
            answerText TEXT NOT NULL,
            FOREIGN KEY(question_id) REFERENCES Questions(id)
        );

        CREATE TABLE IF NOT EXISTS Users (
            username TEXT PRIMARY KEY,
            mail TEXT NOT NULL,
            password TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS Statistics (
            username TEXT PRIMARY KEY,
            averageAnswerTime REAL DEFAULT 0.0,
            totalAnswers INTEGER DEFAULT 0,
            totalGames INTEGER DEFAULT 0,
            correctAnswers INTEGER DEFAULT 0,
            score INTEGER DEFAULT 0,
            FOREIGN KEY(username) REFERENCES Users(username)
        );
        CREATE TABLE IF NOT EXISTS GameSummary (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            correctAnswers INTEGER NOT NULL,
            wrongAnswers INTEGER NOT NULL,
            averageAnswerTime REAL NOT NULL,
            totalAnswers INTEGER NOT NULL,
            timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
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

    const char* insertSampleSQL = R"(
    INSERT INTO Questions (question, correctAnswerIndex) VALUES
    ('What is the capital of France?', 0),                          -- Paris
    ('Which planet is known as the Red Planet?', 1),               -- Mars
    ('What is 2 + 2?', 1),                                         -- 4
    ('What is the largest mammal?', 1),                            -- Blue Whale
    ('Who wrote "Hamlet"?', 1),                                    -- William Shakespeare
    ('What is the speed of light?', 0),                            -- 299,792,458 m/s
    ('Which ocean is the largest?', 2),                            -- Pacific
    ('How many continents are there?', 2),                         -- 7
    ('Who painted the Mona Lisa?', 2),                             -- Leonardo da Vinci
    ('What is the chemical symbol for water?', 0);                 -- H2O

    INSERT INTO Answers (question_id, answerIndex, answerText) VALUES
    -- Q1: Capital of France
    (1, 0, 'Paris'), (1, 1, 'London'), (1, 2, 'Berlin'), (1, 3, 'Madrid'),
    -- Q2: Red Planet
    (2, 0, 'Earth'), (2, 1, 'Mars'), (2, 2, 'Jupiter'), (2, 3, 'Saturn'),
    -- Q3: 2 + 2
    (3, 0, '3'), (3, 1, '4'), (3, 2, '5'), (3, 3, '6'),
    -- Q4: Largest mammal
    (4, 0, 'Elephant'), (4, 1, 'Blue Whale'), (4, 2, 'Giraffe'), (4, 3, 'Shark'),
    -- Q5: Wrote Hamlet
    (5, 0, 'Charles Dickens'), (5, 1, 'William Shakespeare'), (5, 2, 'J.K. Rowling'), (5, 3, 'Mark Twain'),
    -- Q6: Speed of light
    (6, 0, '299,792,458 m/s'), (6, 1, '300,000 km/s'), (6, 2, '150,000 km/s'), (6, 3, '100,000 m/s'),
    -- Q7: Largest ocean
    (7, 0, 'Atlantic'), (7, 1, 'Indian'), (7, 2, 'Pacific'), (7, 3, 'Arctic'),
    -- Q8: Number of continents
    (8, 0, '5'), (8, 1, '6'), (8, 2, '7'), (8, 3, '8'),
    -- Q9: Mona Lisa
    (9, 0, 'Vincent van Gogh'), (9, 1, 'Pablo Picasso'), (9, 2, 'Leonardo da Vinci'), (9, 3, 'Claude Monet'),
    -- Q10: Chemical symbol for water
    (10, 0, 'H2O'), (10, 1, 'CO2'), (10, 2, 'O2'), (10, 3, 'N2');
)";


    exit = sqlite3_exec(db, insertSampleSQL, nullptr, nullptr, &errMsg);
    if (exit != SQLITE_OK)
    {
        std::string error = errMsg;
        sqlite3_free(errMsg);
        throw std::runtime_error("Failed to insert sample questions/answers: " + error);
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
    const char* sqlQuestions = "SELECT id, question, correctAnswerIndex FROM Questions ORDER BY RANDOM() LIMIT ?;";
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
        int correctAnswerIndex = sqlite3_column_int(stmtQ, 2);

        const char* sqlAnswers = "SELECT answerIndex, answerText FROM Answers WHERE question_id = ?;";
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

        std::vector<std::string> answers(4);
        while (sqlite3_step(stmtA) == SQLITE_ROW)
        {
            int index = sqlite3_column_int(stmtA, 0);
            const char* text = reinterpret_cast<const char*>(sqlite3_column_text(stmtA, 1));
            if (index >= 0 && index < 4)
                answers[index] = std::string(text);
        }

        sqlite3_finalize(stmtA);
        questions.emplace_back(questionText, answers, correctAnswerIndex);
    }

    sqlite3_finalize(stmtQ);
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
int sqliteDataBase::submitgamestats(const GameData& data, const LoggedUser& user)
{
    sqlite3* db;
    sqlite3_stmt* stmt;
    int rc;

    std::cout << "[DEBUG] Opening database..." << std::endl;
    rc = sqlite3_open("TriviaDB.sqlite", &db);
    if (rc != SQLITE_OK)
    {
        std::cerr << "[ERROR] Cannot open database: " << sqlite3_errmsg(db) << std::endl;
        return rc;
    }

    sqlite3_busy_timeout(db, 1000);

    std::cout << "[DEBUG] Preparing INSERT OR UPDATE statement for Statistics..." << std::endl;

    std::string sql = R"(
        INSERT INTO Statistics (username, averageAnswerTime, totalAnswers, totalGames, correctAnswers, score)
        VALUES (?, ?, ?, 1, ?, ?)
        ON CONFLICT(username) DO UPDATE SET
            totalGames = totalGames + 1,
            correctAnswers = correctAnswers + excluded.correctAnswers,
            totalAnswers = totalAnswers + excluded.totalAnswers,
            score = score + excluded.score,
            averageAnswerTime = (
                (averageAnswerTime * (totalGames - 1) + excluded.averageAnswerTime) / totalGames
            )
    )";

    rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK)
    {
        std::cerr << "[ERROR] Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return rc;
    }

    sqlite3_bind_text(stmt, 1, user.getUserName().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 2, data.AverangeAnswerTime);
    sqlite3_bind_int(stmt, 3, data.correctAnswerCount + data.WrongAnswerCount);
    sqlite3_bind_int(stmt, 4, data.correctAnswerCount);
    sqlite3_bind_int(stmt, 5, data.correctAnswerCount * 10);

    while ((rc = sqlite3_step(stmt)) == SQLITE_BUSY)
    {
        std::cerr << "[DEBUG] DB is busy, retrying in 100ms..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    if (rc != SQLITE_DONE)
    {
        std::cerr << "[ERROR] Failed to execute statement: " << sqlite3_errmsg(db) << std::endl;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return rc == SQLITE_DONE ? SQLITE_OK : rc;
}



Question sqliteDataBase::getQuestionByTextWithAnswers(const std::string& questionText)
{
    std::cout << "[DEBUG] getQuestionByTextWithAnswers called with question: " << questionText << std::endl;

    const char* sqlQuestion = "SELECT id, correctAnswerIndex FROM Questions WHERE question = ?;";
    sqlite3_stmt* stmtQ;

    if (sqlite3_prepare_v2(db, sqlQuestion, -1, &stmtQ, nullptr) != SQLITE_OK)
        throw std::runtime_error("Failed to prepare getQuestionByText: " + std::string(sqlite3_errmsg(db)));

    if (sqlite3_bind_text(stmtQ, 1, questionText.c_str(), -1, SQLITE_STATIC) != SQLITE_OK)
    {
        sqlite3_finalize(stmtQ);
        throw std::runtime_error("Failed to bind question text");
    }

    int questionId = -1;
    int correctAnswerIndex = 0;

    if (sqlite3_step(stmtQ) == SQLITE_ROW)
    {
        questionId = sqlite3_column_int(stmtQ, 0);
        correctAnswerIndex = sqlite3_column_int(stmtQ, 1);
        std::cout << "[DEBUG] Retrieved questionId: " << questionId << ", correctAnswerIndex: " << correctAnswerIndex << std::endl;
    }
    else
    {
        std::cout << "[DEBUG] Question not found in database." << std::endl;
    }

    sqlite3_finalize(stmtQ);

    if (questionId == -1)
        throw std::runtime_error("Question not found");

    const char* sqlAnswers = "SELECT answerIndex, answerText FROM Answers WHERE question_id = ?;";
    sqlite3_stmt* stmtA;
    if (sqlite3_prepare_v2(db, sqlAnswers, -1, &stmtA, nullptr) != SQLITE_OK)
        throw std::runtime_error("Failed to prepare get answers");

    if (sqlite3_bind_int(stmtA, 1, questionId) != SQLITE_OK)
    {
        sqlite3_finalize(stmtA);
        throw std::runtime_error("Failed to bind question ID");
    }

    std::vector<std::string> answers(4);
    while (sqlite3_step(stmtA) == SQLITE_ROW)
    {
        int index = sqlite3_column_int(stmtA, 0);
        const char* ans = reinterpret_cast<const char*>(sqlite3_column_text(stmtA, 1));

        std::cout << "[DEBUG] Retrieved answer index: " << index << ", text: " << ans << std::endl;

        if (index >= 0 && index < 4)
        {
            answers[index] = std::string(ans);
        }
        else
        {
            std::cout << "[WARNING] Invalid answer index: " << index << std::endl;
        }
    }

    sqlite3_finalize(stmtA);

    std::cout << "[DEBUG] Final answer list:" << std::endl;
    for (size_t i = 0; i < answers.size(); ++i)
    {
        std::cout << "[DEBUG] Answer " << i << ": " << answers[i] << std::endl;
    }

    std::cout << "[DEBUG] Returning Question object" << std::endl;
    return Question(questionText, answers, correctAnswerIndex);
}
