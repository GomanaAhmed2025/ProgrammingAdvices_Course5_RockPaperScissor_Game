#include<iostream>
#include<cstdlib>
#include<ctime>

using namespace std;

enum enGameChoice { Rock = 1, Paper = 2, Scissor = 3 };
enum enWinner { Player = 1, Computer = 2, Draw = 3 };

struct stRoundInfo 
{
	short RoundNumber = 0;
	enGameChoice PlayerChoice;
	enGameChoice ComputerChoice;
	enWinner Winner;
	string WinnerName = "";
};

struct stGameResults
{
	short GameRounds = 0;
	short Player_Points = 0;
	short Computer_Points = 0;
	short Draw_Times = 0;
	enWinner GameWinner;
	string WinnerName = "";
};

int RandomNumber(short From, short To)
{
	int RandNum = 0;

	// (To - From + 1) is the range of numbers
	//  (+ From) to be within the range

	RandNum = rand() % (To - From + 1) + From;
	return RandNum;
}

short ReadHowManyRounds()
{
	short RoundsNumber;

	do
	{
		cout << "How Many rounds from 1 to 10 ? ";
		cin >> RoundsNumber;

	} while (RoundsNumber < 1 || RoundsNumber > 10);

	return RoundsNumber;
}

enGameChoice ReadPlayerChoice()
{
	short Choice;

	do
	{
		cout << "\nYour Choice :  (1) Rock , (2) Paper , (3) Scissor  ? ";
		cin >> Choice;

	} while (Choice < 1 || Choice > 3);

	return (enGameChoice)Choice;
}

enGameChoice GetComputerChoice()
{
	return (enGameChoice)RandomNumber(1, 3);
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
	if (RoundInfo.PlayerChoice == RoundInfo.ComputerChoice)
		return enWinner::Draw;

	switch (RoundInfo.PlayerChoice)
	{
	case enGameChoice::Rock:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
			return enWinner::Computer;
		break;

	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissor)
			return enWinner::Computer;
		break;

	case enGameChoice::Scissor:
		if (RoundInfo.ComputerChoice == enGameChoice::Rock)
			return enWinner::Computer;
		break;
	}

	return enWinner::Player;

}

string WinnerName(enWinner WinnerName)
{
	string ArrWonName[3] = { "Player","Computer","No Winner" };
	return ArrWonName[WinnerName - 1];
}

string ChoiceName(enGameChoice Choice)
{
	string ArrChoiceName[3] = { "Rock","Paper","Scissor" };
	return ArrChoiceName[Choice - 1];
}

void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{

	case enWinner::Player:
		system("color A7");
		break;

	case enWinner::Computer:
		system("color C7");
		cout << "\a";
		break;

	default:
		system("color 67");
		break;
	}
}

void PrintRoundResults(stRoundInfo RoundInfo)
{
	cout << "\n____________ Round[" << RoundInfo.RoundNumber << "] ____________\n\n";
	cout << "Player Choice: " << ChoiceName(RoundInfo.PlayerChoice) << endl;
	cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner:[" << RoundInfo.WinnerName << "]" << endl;
	cout << "__________________________________\n" << endl;

	SetWinnerScreenColor(RoundInfo.Winner);
}

enWinner WhoWonTheGame(short PlayerWonTimes, short ComputerWonTimes)
{
	if (PlayerWonTimes > ComputerWonTimes)
		return enWinner::Player;
	else if (ComputerWonTimes > PlayerWonTimes)
		return enWinner::Computer;
	else 
		return enWinner::Draw;
}

stGameResults FillGameResults(short NumberOfRounds, short PlayerWonTimes, short ComputerWonTimes, short DrawTimes)
{
	stGameResults GameResult;
	GameResult.GameRounds = NumberOfRounds;
	GameResult.Player_Points = PlayerWonTimes;
	GameResult.Computer_Points = ComputerWonTimes;
	GameResult.Draw_Times = DrawTimes;
	GameResult.GameWinner = WhoWonTheGame(PlayerWonTimes, ComputerWonTimes);
	GameResult.WinnerName = WinnerName(GameResult.GameWinner);

	return GameResult;
}

stGameResults PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short PlayerWonTimes = 0 , ComputerWonTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins:\n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.PlayerChoice = ReadPlayerChoice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		if (RoundInfo.Winner == enWinner::Player)
			PlayerWonTimes++;
		else if (RoundInfo.Winner == enWinner::Computer)
			ComputerWonTimes++;
		else
			DrawTimes++;

		PrintRoundResults(RoundInfo);
	}

	return FillGameResults(HowManyRounds, PlayerWonTimes, ComputerWonTimes, DrawTimes);

}

string Tabs(short NumberOfTabs)
{
	string t = "";

	for (int i = 1; i < NumberOfTabs; i++)
		t += "\t";

	return t;
}

void ShowGameOverScreen()
{
	cout << Tabs(2) << "------------------------------------------------------------\n";
	cout << Tabs(2) << "------------------------------------------------------------\n";
	cout << Tabs(2) << "                  + + + Game Over + + + \n";
	cout << Tabs(2) << "------------------------------------------------------------\n";
	cout << Tabs(2) << "------------------------------------------------------------\n\n\n";
}

void ShowFinalGameResult(stGameResults GameResult)
{
	cout << Tabs(2) << "============================================================\n";
	cout << Tabs(2) << "                       [ GAME  RESULT ]                       \n";
	cout << Tabs(2) << "============================================================\n\n";

	cout << Tabs(2) << "  Game Rounds        : " << GameResult.GameRounds << endl;
	cout << Tabs(2) << "  Player Won Times       : " << GameResult.Player_Points << endl;
	cout << Tabs(2) << "  Computer Won Times      : " << GameResult.Computer_Points << endl;
	cout << Tabs(2) << "  Draw Times        : " << GameResult.Draw_Times << endl;
	cout << Tabs(2) << "  Final Winner       : " << GameResult.WinnerName << endl;

	cout << Tabs(2) << "------------------------------------------------------------\n";

	SetWinnerScreenColor(GameResult.GameWinner);

}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char PlayAgain;

	do 
	{
		ResetScreen();
		stGameResults GameResult = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();

		ShowFinalGameResult(GameResult);

		cout << Tabs(2) << "Do You Want To Play Again? (Y/N): ";
		cin >> PlayAgain;

	   } while (PlayAgain == 'Y' || PlayAgain == 'y');

}


int main()
{
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}