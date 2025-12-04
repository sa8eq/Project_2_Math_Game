#include <iostream>
#include <cmath>
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;
enum enLevel { Easy = 1, Med, Hard, Lmix };
enum enOp { Add = 1, Subtract, Multiply, Devide, OpMix};
struct stQuestion
{
	int Number1 = 0;
	int Number2 = 0;
	enLevel Level;
	enOp Op;
	int PlayerAnswer = 0;;
	int CorrectAnswer = 0;
	bool AnswerResult = false;
};
struct stQuizz
{
	stQuestion arrQuestionList[100];
	short NumberOfQuestions;
	enLevel QuestionsLevel;
	enOp OpType;
	short NumberOfWrongAnswer = 0;
	short NumberOfRightAnswer = 0;
	bool isPass = false;
};
short GetNumberOfQuestions()
{
	short NumberOfQuestions = 0;
	do
	{
		cout << "How Many Questions Do You Want To Answer 1 To 10 ";
		cin >> NumberOfQuestions;
	} while (NumberOfQuestions < 1 || NumberOfQuestions>10);
	return NumberOfQuestions;
}
enLevel GetQuestionLevel()
{
	int Level = 0;	
	do
	{
		cout << "What Level of questions you want [1] Easy, [2] Medium, [3] Hard, [4] Mix ";
		cin >> Level;
	} while (Level < 1 || Level>4);
	return (enLevel)Level;
}
enOp GetOperationType()
{
	int Op = 0;
	do
	{
		cout << "What Question Operation Do You Want [1] Add, [2] Subtract, [3] Multiply, [4] Devide, [5] Mix ";
		cin >> Op;
	} while (Op > 5 || Op < 1);
	return (enOp)Op;
}
int RandomNumber(int From, int To)
{
	return rand() % (To - From + 1) + From;
}
string GetResult(bool isPass)
{
	if (isPass)
		return "Pass";
	else
		return "Fail";
}
string GetLevelText(enLevel Level)
{
	switch (Level)
	{
	case enLevel::Easy:
		return "Easy";
		break;
	case enLevel::Med:
		return "Medium";
		break;
	case enLevel::Hard:
		return "Hard";
		break;
	case enLevel::Lmix:
		return "Mix";
		break;
	}
}
string GetOpSymbol(enOp Op)
{
	switch (Op)
	{
	case enOp::Add:
		return "+";
		break;
	case enOp::Subtract:
		return "-";
		break;
	case enOp::Multiply:
		return "*";
		break;
	case enOp::Devide:
		return "/";
		break;
	case enOp::OpMix:
		return "Mix";
		break;
	}
}
int SimpleCalculater(int Number1, int Number2, enOp Op)
{
	switch (Op)
	{
	case enOp::Add:
		return Number1 + Number2;
	case enOp::Subtract:
		return Number1 - Number2;
	case enOp::Multiply:
		return Number1 * Number2;
	case enOp::Devide:
		return Number1 / Number2;
	default:
		return Number1 + Number2;
	}
}
int ReadPlayerAnswer()
{
	int Number = 0;
	cin >> Number;
	return Number;
}
stQuestion GenerateQuestions(enLevel Level, enOp Op)
{
	stQuestion Question;
	if (Level == enLevel::Lmix)
		Level = (enLevel)RandomNumber(1, 3);
	if (Op == enOp::OpMix)
		Op = (enOp)RandomNumber(1, 4);
	Question.Op = Op;
	switch (Level)
	{
	case enLevel::Easy:

		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);

		Question.CorrectAnswer = SimpleCalculater(Question.Number1, Question.Number2, Question.Op);
		Question.Level = Level;

		return Question;

	case enLevel::Med:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);

		Question.CorrectAnswer = SimpleCalculater(Question.Number1, Question.Number2, Question.Op);
		Question.Level = Level;

		return Question;

	case enLevel::Hard:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);

		Question.CorrectAnswer = SimpleCalculater(Question.Number1, Question.Number2, Question.Op);
		Question.Level = Level;

		return Question;
	}

}
void GenerateQuizzQuestions(stQuizz& Quizz)
{
	for (int Question = 1; Question <= Quizz.NumberOfQuestions; Question++)
	{
		Quizz.arrQuestionList[Question] = GenerateQuestions(Quizz.QuestionsLevel, Quizz.OpType);
	}
}
void PrintTheQuestions(stQuizz Quizz, short QuestionNumber)
{
	cout << "\n\n";
	cout << "Question [" << QuestionNumber << "/" << Quizz.NumberOfQuestions << "] \n\n";
	cout << Quizz.arrQuestionList[QuestionNumber].Number1 << endl;
	cout << Quizz.arrQuestionList[QuestionNumber].Number2;
	cout << GetOpSymbol(Quizz.arrQuestionList[QuestionNumber].Op) << endl;
	cout << "_____________\n";
}
void SetScreenColer(bool isPass)
{
	if (isPass)
	{
		system("color 2F");
	}
	else
	{
		system("color 4F");
		cout << "\a";
	}
}
void CorrectTheAnswer(stQuizz& Quizz, int Question)
{
	if (Quizz.arrQuestionList[Question].PlayerAnswer != Quizz.arrQuestionList[Question].CorrectAnswer)
	{
		cout << "Wrong Answer. The Correct Answer is: ";
		cout << Quizz.arrQuestionList[Question].CorrectAnswer << endl;
		Quizz.NumberOfWrongAnswer++;
		cout << "_____________" << endl << endl;
	}
	else
	{
		cout << "Right Answer \n";
		Quizz.NumberOfRightAnswer++;
		cout << "_____________" << endl << endl;
	}

	Quizz.isPass = (Quizz.NumberOfRightAnswer >= Quizz.NumberOfWrongAnswer);

	SetScreenColer(Quizz.isPass);

}
void AskAndCorrectQuestions(stQuizz& Quizz)
{
	for (int Question = 1; Question <= Quizz.NumberOfQuestions; Question++)
	{
		PrintTheQuestions(Quizz, Question);
		Quizz.arrQuestionList[Question].PlayerAnswer = ReadPlayerAnswer();
		CorrectTheAnswer(Quizz, Question);
	}
}
void PrintQuizzResult(stQuizz Quizz)
{
	cout << "\n_____________________________\n\n";
	cout << " Final Result Is " << GetResult(Quizz.isPass);
	cout << "\n_____________________________\n\n";

	cout << "Questions Level is           : " << GetLevelText(Quizz.QuestionsLevel) << endl;
	cout << "Operation Type is            : " << GetOpSymbol(Quizz.OpType) << endl;
	cout << "Number Of Question is        : " << Quizz.NumberOfQuestions << endl;
	cout << "Number Of Correct Answers is : " << Quizz.NumberOfRightAnswer << endl;
	cout << "Number Of Wrong Question is  : " << Quizz.NumberOfWrongAnswer << endl;
}
void ClearScreen()
{
	system("cls");
	system("color 0F");
}
void PlayGame()
{
	stQuizz Quizz;
	Quizz.NumberOfQuestions = GetNumberOfQuestions();
	Quizz.QuestionsLevel = GetQuestionLevel();
	Quizz.OpType = GetOperationType();

	GenerateQuizzQuestions(Quizz);
	AskAndCorrectQuestions(Quizz);
	PrintQuizzResult(Quizz);
}
void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		ClearScreen();
		PlayGame();
		cout << "Do you want to play again Y/N\n";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}
int main()
{
	srand((unsigned)time(NULL));
	StartGame();
	return 0;
}