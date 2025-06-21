#include <iostream>
#include <string>
#include <map>
#include <vector>
class Question
{
private:
	std::string m_question;
	std::vector<std::string> m_possibleAnswers;
	int m_correctAnswerIndex;
public:
	std::map<unsigned int, std::string> getPossibleAnswers();
	std::string getQuestion();
	int getCorrectAnswerId();
	Question(std::string question, std::vector<std::string> possibleAnswers, int correctIndex);
	Question();
	void setQuestion(const std::string& question);
	void setAnswers(const std::map<unsigned int, std::string>& answers);
	void setCorrectAnswerIndex(unsigned int index); 
};