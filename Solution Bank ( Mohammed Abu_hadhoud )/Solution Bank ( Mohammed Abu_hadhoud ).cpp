// Solution Bank ( Mohammed Abu_hadhoud ).cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include<Fstream>
using namespace std;
const string ClientsFileName = "Clients.txt";
void GobackToMainMenu();

enum enMainmenuOptions
{
	eShowListAllClients = 1,
	eShowAddNewClient = 2,
	eShowDeleteClient = 3,
	eShowUpdateClient = 4,
	eShowFindClient = 5,
	eExit = 6
};
struct stClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool IsDeleted = false;
};




//Show All Clients Screen
vector<stClient> LoadClientsDataFromFile(string FileName,string Delimiter = "#//#")
{
	vector<stClient> vClients;
	fstream MyFile(FileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		stClient Client;
		while (getline(MyFile, Line))
		{
			Client.AccountNumber = Line.substr(0, Line.find("#//#"));
			Line.erase(0, Line.find("#//#") + 4);
			Client.PinCode = Line.substr(0, Line.find("#//#"));
			Line.erase(0, Line.find("#//#") + 4);
			Client.Name = Line.substr(0, Line.find("#//#"));
			Line.erase(0, Line.find("#//#") + 4);
			Client.Phone = Line.substr(0, Line.find("#//#"));
			Line.erase(0, Line.find("#//#") + 4);
			Client.AccountBalance = stod(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}
void PrintClientRecord(stClient Client)
{
	cout << "| " << left << setw(15) << Client.AccountNumber;
	cout << "| " << left << setw(10) << Client.PinCode;
	cout << "| " << left << setw(20) << Client.Name;
	cout << "| " << left << setw(15) << Client.Phone;
	cout << "| " << left << setw(15) << fixed << setprecision(2) << Client.AccountBalance;
}
void ShowAllClientsScreen()
{
	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	cout << "\n\t\t\t\t\t Client List ( " << vClients.size() << " ) Client(s)." << endl;
	cout << "===============================" ;
	cout << "=========================================================================================\n" << endl;

	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "Pin Code"; 
	cout << "| " << left << setw(20) << "Name";
	cout << "| " << left << setw(15) << "Phone";
	cout << "| " << left << setw(15) << "Account Balance" << endl;
	cout << "===================================================================" ;
	cout << "=====================================================\n" << endl;
	
	if (vClients.size()==0)
	{
		cout << "\t\t\t\t\t No clients available in the system." << endl;
	}
	else
	{
		for (stClient Client : vClients)
		{
			PrintClientRecord(Client);
			cout << endl;
		}
		cout << "\n========================================================================================="; 
		cout << "===============================\n\n" << endl;
	}
}


//ShowAddNewClientsScreen

vector<string> SplitString(string str, string Delimiter="#//#")
{
	vector<string> vString;
	short pos = 0;
	string sWord;
	while ((pos = str.find(Delimiter)) != std::string::npos)
	{
		sWord = str.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		str.erase(0, pos + Delimiter.length());
	}
	if(str != "")
	{
		vString.push_back(str);
	}
	return vString;
}
stClient ConvertLineToRecord(string Line, string Delimiter = "#//#")
{
	stClient client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Delimiter);
	client.AccountNumber = vClientData[0];
	client.PinCode = vClientData[1];
	client.Name = vClientData[2];
	client.Phone = vClientData[3];
	client.AccountBalance = stod(vClientData[4]);
	return client;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector<stClient>vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open());
	{
		string Line;
		stClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
		}
	}
	MyFile.close();
	return false;
}
stClient ReadNewClient()
{
	stClient Client;
	cout << "Please enter account number? " << endl; 
	getline(cin>>ws, Client.AccountNumber);

	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "Account number [ " << Client.AccountNumber << " ] already exists,\n please enter another account number? " ;
		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "Please enter pin code? " << endl;
	getline(cin , Client.PinCode);
	cout << "Please enter name? " << endl;
	getline(cin, Client.Name);
	cout << "Please enter phone? " << endl;
	getline(cin, Client.Phone);
	cout << "Please enter account balance? " << endl;
	cin >> Client.AccountBalance;
	return Client;

}
string ConvertRecordToLine(stClient Client)
{
	string Line;
	Line = Client.AccountNumber + "#//#" + Client.PinCode + "#//#" + Client.Name + "#//#" + Client.Phone + "#//#" + to_string(Client.AccountBalance);
	return Line;
}
void AddDataLineToFile(string FileName, string Line)
{
	fstream MyFile(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << Line << endl;
		MyFile.close();
	}
}
void AddNewClient()
{
	stClient Client;
	vector<stClient> vClients;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));

}
void AddNewClients()
{
	char AddMore = 'Y';
	do
	{
		cout << "Adding new client:\n" << endl;
		AddNewClient();
		cout << "client added successfully." << endl;
		cout << "Do you want to add more clients? [Y/N]?" << endl;
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');
}
void ShowAddNewClientsScreen()
{
	cout << "======================================" << endl;
	cout << "              Add New Client             " << endl;
	cout << "======================================" << endl;
	AddNewClients();
}

//ShowDeleteClientScreen
string ReadClientAccountNumber()
{
	string AccountNumber;
	cout << "Please enter account number? " << endl;
	getline(cin >> ws, AccountNumber);
	return AccountNumber;
}
bool FindClientByAccountNumber(string AccountNumber, vector<stClient> vClients, stClient& Client)
{
	for (stClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}
void PrintClientCard(stClient Client)
{
	cout << "======================================" << endl;
	cout << "              Client Card             " << endl;
	cout << "======================================" << endl;
	cout << "Account Number: " << Client.AccountNumber << endl;
	cout << "Pin Code: " << Client.PinCode << endl;
	cout << "Name: " << Client.Name << endl;
	cout << "Phone: " << Client.Phone << endl;
	cout << "Account Balance: " << fixed << setprecision(2) << Client.AccountBalance << endl;
}
bool MarkClientAsDeletedByAccountNumber(string AccountNumber, vector<stClient>& vClients)
{
	for (stClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.IsDeleted = true;
		}
	}
	return false;
}
vector<stClient> SaveClientsDataToFile(string FileName, vector<stClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	string Line;
	if (MyFile.is_open())
	{
		for(stClient C : vClients)
		{
			if (C.IsDeleted == false)
			{
				Line = ConvertRecordToLine(C);
				MyFile << Line << endl;
			}
		}
	}
	return vClients;
}


bool DeleteClientByAccountnumber(string AccountNumber, vector<stClient>&vClients)
	{
		stClient Client;
		char Answer = 'N';
		if (FindClientByAccountNumber(AccountNumber, vClients, Client))
		{
			PrintClientCard(Client);
			cout << "Are you sure you want to delete this client? [Y/N] " << endl;
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				MarkClientAsDeletedByAccountNumber(AccountNumber, vClients);
				SaveClientsDataToFile(ClientsFileName, vClients);
				//refresh the clients data in file after deleting the client
				vClients = LoadClientsDataFromFile(ClientsFileName);
				cout << "Client deleted successfully." << endl;
				return true;
			}
		}
		else
		{
			cout << "Client with account number [ " << AccountNumber << " ] not found." << endl;
		}
	}


void ShowDeleteClientScreen()
{
	cout << "======================================" << endl;
	cout << "              Delete Client             " << endl;
	cout << "======================================" << endl;

	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountnumber(AccountNumber, vClients);
}

//ShowUpdateClientScreen
stClient ChangeClientRecord(string AccountNumber)
{
	stClient Client;
	Client.AccountNumber = AccountNumber;
	cout << " please enter new pin code? " << endl;
	getline(cin>>ws, Client.PinCode);
	cout << " please enter new name? " << endl;
	getline(cin, Client.Name);
	cout << " please enter new phone? " << endl;
	getline(cin, Client.Phone);
	cout << " please enter new account balance? " << endl;
	cin >> Client.AccountBalance;
	return Client;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<stClient>& vClients)
{
	stClient Client;
	char Answer = 'N';
	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "Client with account number [ " << AccountNumber << " ] not found." << endl;
		cout << " please enter another account number? " << endl;
		cin >> AccountNumber;
	}

	
		PrintClientCard(Client);
		cout << "Are you sure you want to update this client? [Y/N] " << endl;
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			Client =ChangeClientRecord(AccountNumber);
			for (stClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = Client;
					break;
				}
			}
			SaveClientsDataToFile(ClientsFileName, vClients);
			cout << "Client updated successfully." << endl;
			return true;
		}
	
	
	
		
	
	
}
void ShowUpdateClientScreen()
{
	cout << "======================================" << endl;
	cout << "              Update Client             " << endl;
	cout << "======================================" << endl;
	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClients);
}
//ShowFindClientScreen
void ShowFindClientScreen()
{
	
	cout << "======================================" << endl;
	cout << "              Find Client             " << endl;
	cout << "======================================" << endl;
	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	stClient Client;
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
	}
	else
	{
		cout << "Client with account number [ " << AccountNumber << " ] not found." << endl;
	}

}
void FindsClientScreen()
{
	char FindMore = 'Y';
	do
	{
		system("cls");
		ShowFindClientScreen();
		cout << "Do you want to find more clients? [Y/N]?" << endl;
		cin >> FindMore;

	} while (toupper(FindMore) == 'Y');

}
//exit
void ShowExitScreen()
{
	cout << "\n======================================" << endl; 
	cout << "Good bye." << endl;
	cout << "\n======================================" << endl;
}

//Read main menu option
enMainmenuOptions  ReadMainMenuOption()
{
	short Choice = 0;
	cin >> Choice;
	return (enMainmenuOptions)Choice;
}


void PerformMainMenueOption(enMainmenuOptions MainMenuOption)
{
	switch (MainMenuOption)
	{
	case eShowListAllClients:
	{
		system("cls");
		cout << "You choose to list all clients." << endl;
		ShowAllClientsScreen();
		printf("\nenter go back to main menu ? \n");
		system("pause>0");

		GobackToMainMenu();


		break;
	}
	case eShowAddNewClient:
	{
		system("cls");
		cout << "You choose to add new client." << endl;
		ShowAddNewClientsScreen();
		printf("\nenter go back to main menu ? \n");
		system("pause>0 ");
		GobackToMainMenu();
		break;
	}
	case eShowDeleteClient:
	{
		system("cls");
		cout << "You choose to delete client." << endl;
		ShowDeleteClientScreen();
		printf("\nenter go back to main menu ? \n");
		system("pause>0");
		GobackToMainMenu();
		break;
	}
	case eShowUpdateClient:
	{
		system("cls");
		cout << "You choose to update client." << endl;
		ShowUpdateClientScreen();
		printf("\nenter go back to main menu ? \n");
		system("pause>0");
		GobackToMainMenu();

		break;
	}
	case eShowFindClient:
	{

		system("cls");
		cout << "You choose to find client." << endl;
		FindsClientScreen();
		printf("\nenter go back to main menu ? \n");
		system("pause>0");
		break;
	}
	case eExit:
	{
		
		system("cls");
		ShowExitScreen();
		break;
	}
	default:
	{
		system("cls");

		cout << "Invalid option, please choose a valid option." << endl;
		GobackToMainMenu();
		break;
	}
	}
	
}
void ShowMainMenu()
{
	cout << "======================================" << endl;
	cout << "              Main Menu             " << endl;
	cout << "======================================" << endl;
	cout << "\t[1] : List all clients." << endl;
	cout << "\t[2] : Add new client." << endl;
	cout << "\t[3] : Delete client." << endl;
	cout << "\t[4] : Update client." << endl;
	cout << "\t[5] : Find client." << endl;
	cout << "\t[6] : Exit." << endl;
	cout << "=======================================" << endl;
	cout << "Please choose one of the following options: [1 to 6]? " << endl;

	PerformMainMenueOption(enMainmenuOptions(ReadMainMenuOption()));

}

//Go back to main menu
void GobackToMainMenu()
{
	system("cls");
	cout << "Press any key to go back to main menu." << endl;
	
	ShowMainMenu();
}

//
int main()
{
	ShowMainMenu();
}
