#include "Question.h"
Question::Question(std::string question, std::vector<std::string> possibleAnswers,int correctIndex)
{
	m_question = question;
	m_possibleAnswers = possibleAnswers;
    m_correctAnswerIndex = correctIndex;
}
Question::Question() : m_question(""), m_possibleAnswers({}), m_correctAnswerIndex(0) {} 
std::map<unsigned int, std::string> Question::getPossibleAnswers()
{
    std::map<unsigned int, std::string> answersMap;
    for (size_t i = 0; i < m_possibleAnswers.size(); ++i)
    {
        answersMap[static_cast<unsigned int>(i)] = m_possibleAnswers[i];
    }
    return answersMap;
}

std::string Question::getQuestion()
{
	return this->m_question;
}
int Question::getCorrectAnswerId()
{
	return m_correctAnswerIndex; 
}

void Question::setQuestion(const std::string& question)
{
    m_question = question;
}

void Question::setAnswers(const std::map<unsigned int, std::string>& answers)
{
    m_possibleAnswers.clear();
    for (unsigned int i = 1; i <= answers.size(); ++i)
    {
        auto it = answers.find(i);
        if (it != answers.end())
        {
            m_possibleAnswers.push_back(it->second);
        }
        else
        {
            m_possibleAnswers.push_back(""); 
        }
    }
}

void Question::setCorrectAnswerIndex(unsigned int index)
{
    m_correctAnswerIndex = index;
}