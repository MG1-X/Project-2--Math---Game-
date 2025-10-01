#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

enum enQuestionLevel {Easy = 1, Medium = 2, Hard = 3, Mix_Level = 4};
enum enQuestionType {Add = 1, Sub = 2, Multi = 3, Div = 4, Mix = 5};

struct stQuestion
{
    short Number1 = 0;
    short Number2 = 0;

    enQuestionLevel QuestionLevel = Easy;
    enQuestionType QuestionType = Add;

    short RightAnswer = 0;
    short PlayerAnswer = 0;

};

struct stQuizz
{
    stQuestion Questions_List[100];
    short HowManyQuestion = 0;
    enQuestionLevel QuestionLevel = Easy;
    enQuestionType QuestionType = Add;
    short NumberOfRightQuestions = 0;
    short NumberOfWrongQuestions = 0;
    bool IsPass = true;

};

short ReadHowManyQuestions()
{
    short HowManyQuestions = 0;

    do
    {
        cout << "Please Enter How Many Questions? (1-10): ";
        if (!(cin >> HowManyQuestions)) {
            cin.clear();
            HowManyQuestions = 0;
            continue;
        }
    }
    while (HowManyQuestions < 1 || HowManyQuestions > 10);

    return HowManyQuestions;

}

int RandomNumber(int from, int to)
{
    if (from > to) swap(from, to);
    return rand() % (to - from + 1) + from;
}

enQuestionLevel ReadQuestionsLevel()
{
    short Choice = 0;
    do
    {
        cout << "Please Enter Questions Level [1] Easy, [2] Medium, [3] Hard, [4] Mix: ";
        cin >> Choice;
    } while (Choice < 1 || Choice > 4);

    return (enQuestionLevel) Choice;
}

enQuestionType ReadQuestionType()
{
    short Choice = 0;

    do
    {
        cout << "Please Enter Questions Type [1] Add, [2] Sub, [3] Multi, [4] Div, [5] Mix: ";
        cin >> Choice;
    }
    while (Choice < 1 || Choice > 5);


    return (enQuestionType) Choice;

}

int SimpleCalculator(int number1, int number2, enQuestionType Operator)
{
    switch(Operator)
    {
        case enQuestionType::Add : return number1 + number2;
        case enQuestionType::Sub : return number1 - number2;
        case enQuestionType::Multi : return number1 * number2;
        case enQuestionType::Div : return (number2 != 0) ? number1 / number2 : 0;
        default: return 0;

    }
}

stQuestion GenerateQuestion(enQuestionLevel QuestionLevel, enQuestionType QuestionType)
{
    stQuestion Question;

    if (QuestionLevel == enQuestionLevel::Mix_Level)
    {
        QuestionLevel = (enQuestionLevel)RandomNumber(1,3);
    }
    if (QuestionType == enQuestionType::Mix)
    {
        QuestionType = (enQuestionType)RandomNumber(1,4);
    }

    Question.QuestionType = QuestionType;
    Question.QuestionLevel = QuestionLevel;
    
    switch(QuestionLevel)
    {
        case enQuestionLevel::Easy:
            Question.Number1 = RandomNumber(1,10);
            Question.Number2 = RandomNumber(1,10);
            break;

        case enQuestionLevel::Medium:
            Question.Number1 = RandomNumber(10,50);
            Question.Number2 = RandomNumber(10,50);
            break;

        case enQuestionLevel::Hard:
            Question.Number1 = RandomNumber(50,100);
            Question.Number2 = RandomNumber(50,100);
            break;

        default:
            Question.Number1 = RandomNumber(1,10);
            Question.Number2 = RandomNumber(1,10);
            break;

    }

    Question.RightAnswer = (short)SimpleCalculator(Question.Number1, Question.Number2, Question.QuestionType);
    return Question;

}

void GenerateQuestionsList(stQuizz& Quizz)
{
    for (short i = 0; i < Quizz.HowManyQuestion; i++)
    {
        Quizz.Questions_List[i] = GenerateQuestion(Quizz.QuestionLevel,Quizz.QuestionType);
    }
    
}


void CorrectTheQuestionAnswer(stQuizz& Quizz, short QuestionNumber)
{
    if (Quizz.Questions_List[QuestionNumber].PlayerAnswer != Quizz.Questions_List[QuestionNumber].RightAnswer)
    {
        Quizz.NumberOfWrongQuestions ++;

        cout << "Wrong Answer :-(\n";
        cout << "The Correct answer is ";
        cout << Quizz.Questions_List[QuestionNumber].RightAnswer << endl;
    }
    else
    {
        Quizz.NumberOfRightQuestions ++;

        cout << "Correct Answer :-)\n";
    }
    cout << endl;
}


int GetPlayerAnswer()
{
    int Answer = 0;
    while (!(cin >> Answer)) {
        cin.clear();
        cout << "Invalid input. Enter a number: ";
    }
    return Answer;
}

string GetTypeOfOperator(enQuestionType Operator)
{
    switch(Operator)
    {
        case enQuestionType::Add : return "+";
        case enQuestionType::Sub : return "-";
        case enQuestionType::Multi : return "*";
        case enQuestionType::Div : return "/";
        default: return "Mix";

    }
}

void PrintQuestion(stQuizz &Quizz, short QuestoinNumber)
{
    cout << "\n";
    cout << "Question [" << QuestoinNumber + 1 << "/" << Quizz.HowManyQuestion << "]\n\n";
    cout << Quizz.Questions_List[QuestoinNumber].Number1 << " "
         << GetTypeOfOperator(Quizz.Questions_List[QuestoinNumber].QuestionType) << " "
         << Quizz.Questions_List[QuestoinNumber].Number2 << " = ?" << endl;
    cout << "----------------\n";

}

void AskAndCorrectQuestionListAnswers(stQuizz& Quizz)
{
    for (short Question = 0; Question < Quizz.HowManyQuestion; Question++)
    {
        PrintQuestion(Quizz,Question);
        Quizz.Questions_List[Question].PlayerAnswer = (short)GetPlayerAnswer();
        CorrectTheQuestionAnswer(Quizz,Question);
    }

    Quizz.IsPass = (Quizz.NumberOfRightQuestions >= Quizz.NumberOfWrongQuestions);
}

string GetQuestionLevelName(enQuestionLevel QuestionLevel)
{
    string arr[4] = {"Easy", "Medium", "Hard", "Mix"};
    int idx = (int)QuestionLevel - 1;
    if (idx < 0 || idx > 3) idx = 0;
    return arr[idx];
}

string PassOrFail(bool IsPass)
{
    return (IsPass) ? "Pass" : "Fail";
}

void PrintResults(const stQuizz& Quizz)
{

    cout << "________________________________\n\n";
    cout << "   Final Results is " << PassOrFail(Quizz.IsPass) << endl;
    cout << "________________________________\n";
    cout <<"Number of Questions : "<< Quizz.HowManyQuestion << endl;
    cout << "Questions Level :"<< GetQuestionLevelName(Quizz.QuestionLevel) << endl;
    cout << "Operatoin Type : " << GetTypeOfOperator(Quizz.QuestionType) << endl; 
    cout << "Number of Right Answer :"<< Quizz.NumberOfRightQuestions << endl;
    cout << "Number of Wrong Answer :" << Quizz.NumberOfWrongQuestions << endl;
    cout << "________________________________\n";

}

void PlayMathGame()
{

    stQuizz Quizz;
    
    Quizz.HowManyQuestion = ReadHowManyQuestions();
    Quizz.QuestionLevel = ReadQuestionsLevel();
    Quizz.QuestionType= ReadQuestionType();

    GenerateQuestionsList(Quizz);
    AskAndCorrectQuestionListAnswers(Quizz);
    PrintResults(Quizz);

    
}


void StartGame()
{

    srand((unsigned)time(NULL));

    char PlayAgain = 'y';
    do
    {
        system("cls");

        PlayMathGame();

        cout << "Do you want to play again (Y/N)? \n";
        cin >> PlayAgain;

    } while(PlayAgain == 'Y' || PlayAgain == 'y');
    

}

int main()
{
    StartGame();
    return 0;
}
