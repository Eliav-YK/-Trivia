#pragma once
#include <iostream>
#include <string>
#include <vector> 
#include "Question.h"
#include <map>
class Room;
#define BIGGEST_MESSAGE 1098
#define SUCCESS 0x00 // 0
#define FAILURE 0x01 // 1
#define RESPOND_LOGIN 51
#define RESPOND_SIGNUP 50
#define RESPOND_ERROR 55
#define SUCCESS 0x00 
#define FAILURE 0x01 
#define REQUEST_LOGIN 114
#define REQUEST_SIGNUP 115
#define REQUEST_LOGOUT 122
#define REQUEST_GET_ROOMS 117
#define REQUEST_GET_PLAYERS_IN_ROOM 118
#define REQUEST_LEAVE_ROOM 152
#define REQUEST_JOIN_ROOM 119
#define REQUEST_CREATE_ROOM 120
#define REQUEST_HIGH_SCORE 121
#define REQUEST_ERROR 123
#define REQUEST_HIGH_SCORES 155
#define REQUEST_GET_ROOM_STATE 142
#define REQUEST_CLOSE_ROOM 159
#define REQUEST_START_GAME 909
#define REQUEST_GET_GAME_RESULTS 162
#define REQUEST_SUBMIT_ANSWER 161
#define REQUEST_GET_QUESTION 160
#define REQUEST_START_TRIVIA 512
#define REQUEST_BACK_TO_MENU 152

#define RESPOND_LOGOUT 60
#define RESPOND_GET_ROOMS 61
#define RESPOND_GET_PLAYERS_IN_ROOM 62
#define RESPOND_JOIN_ROOM 63
#define RESPOND_CREATE_ROOM 64
#define RESPOND_HIGH_SCORES 65
#define RESPOND_SIGNOUT 222
#define RESPOND_CLOSE_ROOM 321
#define RESPOND_START_GAME 322
#define RESPOND_GET_ROOM_STATE 323
#define RESPOND_LEAVE_ROOM 324
#define RESPOND_SUBMIT_ANSWER 325
#define RESPOND_GET_GAME_RESULTS 326
#define RESPOND_GET_QUESTION 327
class IRequestHandler;
struct RequestInfo
{
	unsigned int id;                     // קוד ההודעה (מה-byte הראשון)
	time_t recivalTime;                  // זמן קבלת הבקשה
	std::vector<unsigned char> buffer;   // תוכן הבקשה עצמה (JSON)
};

struct RequestResult
{
	std::string  response;
	IRequestHandler* requestHandler;
	std::string username;
};
// responses structs for Sending messagees
struct LoginResponse : public RequestResult
{
	unsigned int status;

public:
	LoginResponse(const std::string& inResponse, IRequestHandler* inHandler, const std::string& inUsername, unsigned int inStatus)
		: status(inStatus)
	{
		response = inResponse;
		requestHandler = inHandler;
		username = inUsername;
	}
};

struct SignUpResponse : public RequestResult
{
	unsigned int status;

public:
	SignUpResponse(const std::string& inResponse, IRequestHandler* inHandler, const std::string& inUsername, unsigned int inStatus)
		: status(inStatus)
	{
		response = inResponse;
		requestHandler = inHandler;
		username = inUsername;
	}
};

struct ErrorResponse : public RequestResult
{
	std::string message;

public:
	ErrorResponse(const std::string& inResponse, IRequestHandler* inHandler, const std::string& inUsername, const std::string& inMessage)
		: message(inMessage)
	{
		response = inResponse;
		requestHandler = inHandler;
		username = inUsername;
	}
};
struct SignoutRequest : public RequestResult
{
	std::string username;
};

struct Response
{
	std::string response;
};

// requests over here for the Reciving information 
struct Request
{
	unsigned int id;
	time_t recivalTime;
	std::string buffer;
};
struct LoginRequest : public Request
{
	std::string username;
	std::string password;

public:
	LoginRequest(unsigned int inId, const time_t& inRecivalTime, const std::string& inBuffer, const std::string& inUsername, const std::string& inPassword)
		: username(inUsername), password(inPassword)
	{
		id = inId;
		recivalTime = inRecivalTime;
		buffer = inBuffer;
	}
};
struct SignupRequest : public Request
{
	std::string username;
	std::string password;
	std::string email;

public:
	SignupRequest(unsigned int inId, const time_t& inRecivalTime, const std::string& inBuffer, const std::string& inUsername, const std::string& inPassword, const std::string& inEmail)
		: username(inUsername), password(inPassword), email(inEmail)
	{
		id = inId;
		recivalTime = inRecivalTime;
		buffer = inBuffer;
	}
};
struct LogoutResponse
{
	unsigned int status;
};

struct GetRoomsResponse
{
	std::vector<Room> rooms;
};

struct GetPlayersInRoomResponse
{
	std::vector<std::string> players;
};
struct JoinRoomResponse
{
	unsigned int status;
};

struct CreateRoomResponse
{
	unsigned int status;
};

struct HighScoreResponse
{
	std::string highScores;
	std::string statistics;
};
struct GetPlayersInRoomRequest {};

struct JoinRoomRequest
{
	unsigned int roomId;
};

struct CreateRoomRequest
{
	std::string roomName;
	unsigned int maxUsers;
	unsigned int questionCount;
	unsigned int answerTimeout;
};
// normal structs
struct RoomData
{
	unsigned int id;
	std::string name;
	unsigned int maxplayers;
	unsigned int NumOfQuestions;
	unsigned int timePerQuestion;
	unsigned int isActive;
};
struct GameData
{
	std::string username;
	Question currentQuestion;
	unsigned int correctAnswerCount;
	unsigned int WrongAnswerCount;
	unsigned int AverangeAnswerTime;
	bool hasFinished; 

	GameData()
		: currentQuestion(Question()), correctAnswerCount(0),
		WrongAnswerCount(0), AverangeAnswerTime(0), hasFinished(false) {}
};

struct HighScoresListResponse
{
	std::vector<std::string> highScores;
};

struct CloseRoomResponse
{
	std::string status;
};

struct StartGameResponse
{
	std::string  status;
};

struct LeaveRoomResponse
{
	std::string leave_room;
};

struct GetRoomStateResponse
{
	unsigned int status;
	bool hasGameBegun;
	std::vector<std::string> players;
	unsigned int AnswerCount;
	unsigned int answerTimeOut;
};
struct SubmitAnswerResponse
{
	unsigned int status;
};
struct LeaveGameResponse
{
	unsigned int status;
};
struct PlayerResults
{
	std::string Username;
	unsigned int CorrectAnswersCount;
	unsigned int WrongAnswerCount;
	float averageAnswerTime;
};

struct GetGameResultsResponse
{
	unsigned int status;
	std::vector<PlayerResults> results;
};
struct GetQuestionResponse
{
	unsigned int status;
	std::string question;
	std::map<unsigned int, std::string> answers;
};
struct SubmitAnswerReq
{
	unsigned int answer_id;
	long time_to_answer;
};