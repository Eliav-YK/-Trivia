#include <iostream>
#include "AllStructs.h"
#include <string>
#include <vector>
class Question
{
private:
	std::string m_question;
	std::vector<std::string> m_possibleAnswers;
public:
	std::string getPossibleAnswers();
	std::vector<std::string> getQuestion();
	int getCorrectAnswerId();


};