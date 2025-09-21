#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};

sClient Client;

enum enChoose
{
	eQuckWithdraw = 1,
	eNormalWithdrqw = 2,
	eDeposit = 3,
	eCheckBalance = 4,
	eChangePassword = 5,
	eLongout = 6
};

enum enQucikWithdraw
{
	eone = 1,
	eTwo = 2,
	eThree = 3,
	eFour = 4,
	eFive = 5,
	eSix = 6,
	eSeven = 7,
	eEight = 8,
	eExixt = 9
};

void ShowATMMenue();

void Login();

int ReadNumber(string Message = "")
{
	int Number;
	cout << Message;
	cin >> Number;
	return Number;
}

vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord; // define a string variable
	// use find() function to get the position of the delimiters
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); // store the word
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length()); /* erase() until
		positon and move to next word. */
	}
	if (S1 != "")
	{
		vString.push_back(S1); // it adds last word of the string.
	}
	return vString;
}

void DisplayScreen(string Message)
{
	cout << "____________________________________\n";
	cout <<"\t     " << Message;
	cout << "\n____________________________________\n";
}

void DisplayScreenBig(string Message)
{
	cout << "===================================================\n";
	cout << "\t\t" << Message << "\n";
	cout << "===================================================\n";

}

string ReadStringInput(string Message)
{
	string Input;
	cout << Message << endl;
	getline(cin >> ws, Input);
	return Input;
}

void ReadAccountNumberAndPinCode()
{
	Client.AccountNumber = ReadStringInput("Enter Account Number? ");
	Client.PinCode = ReadStringInput("Enter Pin? ");
}

sClient ConverClientLineToRecord(string Line, string sparator = "#//#")
{
	vector<string> vInormationClient = SplitString(Line, sparator);
	sClient Client;

	Client.AccountNumber  = vInormationClient[0];
	Client.PinCode		  = vInormationClient[1];
	Client.Name			  = vInormationClient[2];
	Client.Phone		  = vInormationClient[3];
	Client.AccountBalance = stod(vInormationClient[4]);

	return Client;
}

bool FindClientByAccountNumberAndPinCode(sClient& Client, string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		sClient ClientFromFile;
		while (getline(MyFile, Line))
		{
			ClientFromFile = ConverClientLineToRecord(Line);
			if (Client.AccountNumber == ClientFromFile.AccountNumber && Client.PinCode == ClientFromFile.PinCode)
			{
				Client = ClientFromFile;
				MyFile.close();
				return true;
			}
		}
	}

	MyFile.close();
	return false;
}

enChoose ReadChoose()
{
	short Choose;
	cout << "Chose what do you want to do? [1 to 6]?\n";
	cin >> Choose;
	return (enChoose)Choose;
}

void GoBackToATMMenue()
{
	cout << "\n\nPress any key to go back to main menue...";
	system("pause>0");
	ShowATMMenue();
}

void ShowBalance()
{
	cout << "Your Balance is " << Client.AccountBalance << endl;
}

void CheckBalace() 
{
	DisplayScreenBig("Check Balace Screen");
	ShowBalance();

}

enQucikWithdraw ReadChooseQuickWithdraw()
{
	short Choose;
	cout << "Choose what to withdraw from[1] to [8] ? ";
	cin >> Choose;
	return (enQucikWithdraw)Choose;
}

short AmountWantWithDraw(enQucikWithdraw enChoose)
{
	switch (enChoose)
	{
	case eone:
		return 20;
	case eTwo:
		return 50;
	case eThree:
		return 100;
	case eFour:
		return 200;
	case eFive:
		return 400;
	case eSix:
		return 600;
	case eSeven:
		return 800;
	case eEight:
		return 1000;
	case eExixt:
		ShowATMMenue();
		return 0;
		break;
	}

}

void ShowScreenQuickWithdraw()
{
	DisplayScreenBig("Quick Withdraw");
	cout << "\t[1] " << left << setw(10) << "20" << "\t[2] 50 \n";
	cout << "\t[3] " << left << setw(10) << "100" << "\t[4] 200 \n";
	cout << "\t[5] " << left << setw(10) << "400" << "\t[6] 600 \n";
	cout << "\t[7] " << left << setw(10) << "800" << "\t[8] 1000 \n";
	cout << "\t[9] Exit\n";
	cout << "=======================================================\n";
	ShowBalance();
}

bool IsWithDrawAccept(int AmoutWithdraw)
{
	return AmoutWithdraw <= Client.AccountBalance;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}

vector <sClient> LoadCleintsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConverClientLineToRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

void SaveClientsInFile(vector<sClient> Clients,string FileName) 
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	if (MyFile.is_open())
	{
		for (const sClient& ClientFromv : Clients)
		{
			if (!Client.MarkForDelete)
			{
				MyFile << ConvertRecordToLine(ClientFromv) << endl;
			}
		}
	}
	MyFile.close();
}

void SaveWithDrawInFile(string FileName)
{

	vector <sClient> Clients = LoadCleintsDataFromFile(FileName);
	
	for (sClient& ClientFromFile : Clients)
	{
		if (ClientFromFile.AccountNumber == Client.AccountNumber)
		{
			ClientFromFile = Client;
			break;
		}
	}
	
	SaveClientsInFile(Clients, ClientsFileName);
}

char ReadYesOrNo()
{
	char sure;
	cout << "\n\nAre you sure you want perfrom this transcation? y/n ?";
	cin >> sure;
	return sure;
}

void ExcutionWithDraw(int AmountWantwithdraw)
{
	Client.AccountBalance -= AmountWantwithdraw;
	SaveWithDrawInFile(ClientsFileName);
	cout << "\n\nDone Successfully. New balance is " << Client.AccountBalance << endl;
}

void QucikWithdraw()
{
	system("cls");
	ShowScreenQuickWithdraw();
	short AmountWantwithdraw = AmountWantWithDraw(ReadChooseQuickWithdraw());
	
	if (IsWithDrawAccept(AmountWantwithdraw))
	{

		if (toupper(ReadYesOrNo()) == 'Y')
		{
			ExcutionWithDraw(AmountWantwithdraw);
		}

	}
	else
	{
		cout << "\nThe amount exceds your balace, make another choice.\n";
		cout << "Press AnyKey to continue...";
		system("pause>0");
		QucikWithdraw();
	}
}

int ReadNumberComplicationsFromfive()
{
	int Number, NumberAccept;
	do
	{
		Number = ReadNumber("Enter an amount multiple of 5's ? ");
		NumberAccept = (Number % 5 == 0);
	} while (!NumberAccept);

	return Number;
}

void NormalWithdraw()
{
	system("cls");
	int AmountWantwithdraw;
	DisplayScreenBig("Normal Withdraw Screen");
	ShowBalance();
	AmountWantwithdraw = ReadNumberComplicationsFromfive();


	if (IsWithDrawAccept(AmountWantwithdraw))
	{
		if (toupper(ReadYesOrNo()) == 'Y')
		{
			ExcutionWithDraw(AmountWantwithdraw);
		}
	}
	else
	{
		cout << "\nThe amount exceds your balace, make another choice.\n";
		cout << "Press AnyKey to continue...";
		system("pause>0");
		NormalWithdraw();
	}



}

int ReadPostiveDesposit()
{ 
	int Number;
	do
	{
		cout << "\nEnter a positive Deposit Amount? ";
		cin >> Number;
	} while (Number <= 0);
	
	return Number;
}

void Deposit()
{
	DisplayScreenBig("Deposit Screen");
	int DepositAmount = ReadPostiveDesposit();

	if (toupper(ReadYesOrNo()))
	{
		ExcutionWithDraw(-DepositAmount);
	}
}

void ChangePasswordFromFile(string NewPassword, string FileName)
{
	Client.PinCode = NewPassword;
	vector <sClient> Clients = LoadCleintsDataFromFile(FileName);
	
	for (sClient& ClientFromFile : Clients)
	{
		if (ClientFromFile.AccountNumber == Client.AccountNumber)
		{
			ClientFromFile = Client;
			break;
		}
	}
	SaveClientsInFile(Clients, FileName);
}

void stepsChangePassword()
{
	string CurrentPassword, NewPassword, ConfirmPassword;
	bool CurrentPassEqualLastPass = true, IsNewEqualConfirmPassword = true;
	// ?????? ?? ?? ???????? ???? ???? ?????? ??????? ????? ?? ????? ???? ??????
	do
	{
		if (!CurrentPassEqualLastPass)
		{
			cout << "\nThe entered password is not equal to the current password.\n";
		}

		CurrentPassword = ReadStringInput("Please Enter Current Password? ");
		CurrentPassEqualLastPass = (CurrentPassword == Client.PinCode);

	} while (!(CurrentPassEqualLastPass));

	// ?????? ?? ?? ?????? ??????? ????? ????? ????? ???????
	do
	{
		if (!IsNewEqualConfirmPassword)
		{
			cout << "\nThe New Password Not Equal Confirm Password\n";
		}

		NewPassword = ReadStringInput("Please Enter New Password");
		ConfirmPassword = ReadStringInput("Confirm Password");

		IsNewEqualConfirmPassword = (NewPassword == ConfirmPassword);
	} while (!IsNewEqualConfirmPassword);

	ChangePasswordFromFile(ConfirmPassword, ClientsFileName);
	cout << "\nSuccessfly Change Passwrod.\n";

}

void ChangePassword()
{
	DisplayScreenBig("Change Password");
	stepsChangePassword();

}

void ControldSystemATM(enChoose Choose)
{
	system("cls");
	switch (Choose)
	{
	case eQuckWithdraw:
		QucikWithdraw();
		GoBackToATMMenue();
		break;
	case eNormalWithdrqw:
		NormalWithdraw();
		GoBackToATMMenue();
		break;
	case eDeposit:
		Deposit();
		GoBackToATMMenue();
		break;
	case eCheckBalance:
		CheckBalace();
		GoBackToATMMenue();
		break;
	case eChangePassword:
		ChangePassword();
		GoBackToATMMenue();
		break;
	case eLongout:
		Login();
		break;

	}

}

void ShowATMMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tATM Main Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposit.\n";
	cout << "\t[4] Check Balace.\n";
	cout << "\t[5] Change Password.\n";
	cout << "\t[6] Logout.\n";
	cout << "===========================================\n";
	ControldSystemATM(ReadChoose());
}

void Login()
{
	bool valid = false;
	do
	{
		system("cls");
		DisplayScreen("Login Screen");
		cout << "hint:\nAccount Number: A150\n";
		cout << "Password: 123456\n\n";
		if (valid)
		{
			cout << "Invalid Account Number/PinCode!\n";
		}

		ReadAccountNumberAndPinCode();
		valid = !FindClientByAccountNumberAndPinCode(Client, ClientsFileName);
	} while (valid);
	ShowATMMenue();
}

int main()
{
	Login();
}

