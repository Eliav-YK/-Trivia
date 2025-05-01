#pragma once
#include <iostream>
#include <map>
#include "AllStructs.h"
#include "LoggedUser.h"
#include <vector>
using std::vector;
using std::string;
class Question
{
private:
	string m_question;
	vector<string> m_possibleAnswers;
private:
	string getCorrectAnswer();
	string getPossibleAnwsers();
	string getCorrectAnswer();
};
