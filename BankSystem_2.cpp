#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <cctype>
#include <ctime>

using namespace std;

enum enOpration { Show = 1, Add = 2, Delete = 3, Update = 4, Find = 5, TransActions = 6, ManageUser = 7, Logout = 8 };
enum enTransActions { Deposit = 1, Withdraw = 2, TotalBalances = 3, MainMenue = 4 };
enum enUser { uShow = 1, uAdd = 2, uDelete = 3, uUpdate = 4, uFind = 5, uMainWindo = 6 };
enum enPermissions { pNone = 0, pShow = 1, pAdd = 2, pDelete = 4, pUpdate = 8, pFind = 16, pTransactions = 32, pManageUser = 64 };
const string ClientFile = "Clients.txt";
const string UserFile = "User.txt";


// Struct to hold client data
struct stClient
{
	string AccountNumber = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0;
	bool MarkForDelete = false;
};
//Bank Extension cours 8
struct stUser {
	string UserName;    // admin
	string PassWord;      //0000
	int Granted; //all Permissions =-1
	bool MarkForDelete = false;
};


// Splits a string into words and stores them in a vector
vector<string> SplitString(string S9, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord;
	while ((pos = S9.find(Delim)) != std::string::npos)
	{
		sWord = S9.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S9.erase(0, pos + Delim.length());
	}
	if (S9 != "")
	{
		vString.push_back(S9);
	}
	return vString;
}

// Converts a client record to a single line string
string ConvertRecordToLine(stClient Client, string Separator = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Separator;
	stClientRecord += Client.PinCode + Separator;
	stClientRecord += Client.Name + Separator;
	stClientRecord += Client.Phone + Separator;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}

// Converts a single line string to a client record
stClient ConvertLineToRecord(string Line, string Separator = "#//#")
{
	stClient Client;
	vector<string> vClientData = SplitString(Line, Separator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);
	return Client;
}

// Prints a client's record to the console
void PrintClientRecord(stClient Client)
{

	cout << "Account Number: " << Client.AccountNumber << endl;
	cout << "PinCode       : " << Client.PinCode << endl;
	cout << "Name          : " << Client.Name << endl;
	cout << "Phone         : " << Client.Phone << endl;
	cout << "Account Balance: " << Client.AccountBalance << endl;
}

// Appends a data line to a file
void AddDataLineToFile(string FileName, string strDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);//
	if (MyFile.is_open())
	{
		MyFile << strDataLine << endl;
		MyFile.close();
	}
}

// Loads client data from a file into a vector of stClient
vector<stClient> LoadClientsDataFromFile(string FileName)
{
	vector<stClient> vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			vClient.push_back(ConvertLineToRecord(Line));
		}
		MyFile.close();
	}
	return vClient;
}

// Prints all client data in a formatted table
void PrintAllClientsData(vector<stClient> vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).\n";
	cout << "---------------------------------------------------------------------------------------------------------\n";
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n---------------------------------------------------------------------------------------------------------\n";
	for (stClient& Client : vClients)
	{
		cout << "| " << left << setw(15) << Client.AccountNumber;
		cout << "| " << left << setw(10) << Client.PinCode;
		cout << "| " << left << setw(40) << Client.Name;
		cout << "| " << left << setw(12) << Client.Phone;
		cout << "| " << left << setw(12) << Client.AccountBalance << endl;
	}
	cout << "---------------------------------------------------------------------------------------------------------\n";
}

// Finds a client by account number
bool FindClientByAccountNumber(string AccountNumber, vector<stClient> vClients, stClient& Client)
{
	for (stClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

// Saves client data from a vector to a file, overwriting the file
vector<stClient> SaveClientsDataToFile(string FileName, vector<stClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out); // overwrite
	if (MyFile.is_open())
	{
		for (stClient& C : vClients)
		{
			if (!C.MarkForDelete)
			{
				MyFile << ConvertRecordToLine(C) << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

// Deletes a client record by account number
bool DeleteClientByAccountNumber(string AccountNumber, vector<stClient>& vClients, string File)
{
	stClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);
		cout << "\n\nAre you sure you want to delete this client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (stClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C.MarkForDelete = true;
					break;
				}
			}
			SaveClientsDataToFile(File, vClients);
			// Refresh clients after saving
			vClients = LoadClientsDataFromFile(File);
			cout << "\n\nClient Deleted Successfully.\n";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is NOT Found!\n";
	}
	return false;
}

bool DepositClientByAccountNumber(string AccountNumber, vector<stClient>& vClients, string File, double amount)
{
	stClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);
		cout << "\n\nAre you sure you want to Deposit in this account? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (stClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C.AccountBalance += amount;
					break;
				}
			}
			SaveClientsDataToFile(File, vClients);
			// Refresh clients after saving
			vClients = LoadClientsDataFromFile(File);
			cout << "\n\nClient Deleted Successfully.\n";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is NOT Found!\n";
	}
	return false;
}

// Reads updated client information (except account number)
stClient ChangeClientRecord(string AccountNumber)
{
	stClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter Account Balance? ";
	cin >> Client.AccountBalance;
	return Client;
}

// Updates a client record by account number
bool UpdateClientByAccountNumber(string AccountNumber, vector<stClient>& vClients, string File)
{
	stClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);
		cout << "\n\nAre you sure you want to update this client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (stClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveClientsDataToFile(File, vClients);
			cout << "\n\nClient Updated Successfully.\n";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is NOT Found!\n";
	}
	return false;
}


void MainList();
void ShowMainMenu()
{
	system("cls");
	cout << "\n=============================================\n";
	cout << "             Main Menu Screen  \n";
	cout << "=============================================\n";
	cout << "[1] Show Clients List\n";
	cout << "[2] Add New Client\n";
	cout << "[3] Delete Client\n";
	cout << "[4] Update Client Information\n";
	cout << "[5] Find Client\n";
	cout << "[6] Transactions Menu\n";
	cout << "[7] Manage User Menu\n";
	cout << "[8] Logout\n";
	cout << "=============================================\n";

}

void PrintShowList()
{

	cout << "\n=====================================\n";
	cout << "\t   Show Client Menue Screen\n";
	cout << "=====================================\n";

}
void PrintDeleteList()
{

	cout << "\n=====================================\n";
	cout << "\t   Show Delete Menue Screen\n";
	cout << "=======================================\n";

}
void PrintDepositList()
{

	cout << "\n========================================\n";
	cout << "\t   Show Deposit Menue Screen\n";
	cout << "==========================================\n";

}
void PrintUpdateList()
{

	cout << "\n=====================================\n";
	cout << "\t   Show Update Menue Screen\n";
	cout << "=====================================\n";

}
void PrintFindList()
{

	cout << "\n=====================================\n";
	cout << "\t   Show Find Menue Screen\n";
	cout << "=====================================\n";

}


using namespace std;

short ReadNumberMainMenu() {
	short number = 0;
	cout << "Choose what do you want to do? [1 to 8]? ";
	while (!(cin >> number) || number < 1 || number >8) {
		cout << "Invalid Choice. Please enter a number between 1 and 8: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return number;
}
short ReadNumberTransActionsMenu() {
	short number = 0;
	cout << "Choose what do you want to do? [1 to 4]? ";
	while (!(cin >> number) || number < 1 || number >4) {
		cout << "Invalid Choice. Please enter a number between 1 and 4: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return number;
}

void GoBackToMainMenu() {

	cout << "\nPress any key to go back to the Main Menu...";
	system("pause>0");

	ShowMainMenu();
}

void  PrintClientsList() {

	vector <stClient> Data = LoadClientsDataFromFile(ClientFile);
	PrintAllClientsData(Data);

}

stClient ReadNewClientWithoutNum(stClient Client)
{
	cout << "Enter PinCode ? ";
	getline(cin, Client.PinCode);

	cout << "Enter Name ? ";
	getline(cin, Client.Name);

	cout << "Enter Phone ? ";
	getline(cin, Client.Phone);

	cout << "Enter Account Balance ? ";

	while (!(cin >> Client.AccountBalance)) {
		cout << "Invalid Input. Please enter a valid number for the balance: ";


		cin.clear();


		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}

	return Client;
}

void AddClientList() {
	stClient Client;
	vector<stClient> vClients = LoadClientsDataFromFile(ClientFile);

	char KeepGoing = 'y';

	do
	{

		cout << "Enter Account Number ? ";
		getline(cin >> ws, Client.AccountNumber);


		while (FindClientByAccountNumber(Client.AccountNumber, vClients, Client))
		{
			cout << "Account number [" << Client.AccountNumber << "] already exists.Please enter another one ? ";
			getline(cin >> ws, Client.AccountNumber);

		}
		Client = ReadNewClientWithoutNum(Client);
		string strDataLine = ConvertRecordToLine(Client);
		AddDataLineToFile(ClientFile, strDataLine);
		cout << "\nClient successfully added.\n";
		PrintClientRecord(Client);

		cout << "\nDo you want add a new client ( y/n ) ? ";
		cin >> KeepGoing;

	} while (tolower(KeepGoing) == 'y');

}



void DeleteClientList()
{
	vector <stClient> vClients = LoadClientsDataFromFile(ClientFile);
	stClient Client;
	PrintDeleteList();
	cout << endl;

	cout << "Please enter the account number you wish to delete: ";
	cin >> Client.AccountNumber;
	DeleteClientByAccountNumber(Client.AccountNumber, vClients, ClientFile);

}
void UpdateClientList()
{

	PrintUpdateList();
	vector <stClient> vClients = LoadClientsDataFromFile(ClientFile);
	stClient Client;

	cout << "Please enter the account number you wish to Update: ";
	cin >> Client.AccountNumber;
	UpdateClientByAccountNumber(Client.AccountNumber, vClients, ClientFile);

}

void FindClinetList() {
	PrintFindList();
	vector <stClient> vClients = LoadClientsDataFromFile(ClientFile);
	stClient Client;

	cout << "Enter the account number to view details : ";
	cin >> Client.AccountNumber;
	if (FindClientByAccountNumber(Client.AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);
	}

	else
	{

		for (int i = 1; i <= 4; i++)
		{
			cout << "\nAccount not found. Please try again."
				<< " You have " << 4 - i << " attempt(s) remaining."
				<< "\nEnter account number: ";
			cin >> Client.AccountNumber;

			if (FindClientByAccountNumber(Client.AccountNumber, vClients, Client))
			{
				PrintClientRecord(Client);
				return;
			}

		}
		cout << "\n\nError: Client not found after 0 attempts.";
	}


}

void ShowTransactionsMenuScreen() {
	system("cls");
	string separator = "==========================================";

	cout << "\n" << separator << "\n";
	cout << "\t Transactions Menue Screen\n";
	cout << separator << "\n\n";

	cout << "[1] Deposit.\n";
	cout << "[2] Withdraw.\n";
	cout << "[3] Total Balances.\n";
	cout << "[4] Main Menue.\n";

	cout << "\n" << separator << "\n";

}

void DepositScreen()
{
	stClient Client;
	vector<stClient> vClients = LoadClientsDataFromFile(ClientFile);
	double amount;

	cout << "Enter the account number you want to deposit into: ";
	cin >> Client.AccountNumber;

	char Answer = 'n';
	if (FindClientByAccountNumber(Client.AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);

		cout << "\nEnter the amount you want to deposit: ";
		cin >> amount;

		cout << "\nAre you sure you want to deposit this amount into the account? (y/n): ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			for (stClient& C : vClients)
			{
				if (C.AccountNumber == Client.AccountNumber)
				{
					C.AccountBalance += amount;
					break;
				}
			}

			SaveClientsDataToFile(ClientFile, vClients);

			cout << "\n\nAmount deposited successfully.\n";
			cout << "New balance: " << Client.AccountBalance + amount << endl;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << Client.AccountNumber << ") was NOT found!\n";
	}
}


void WithdrawScreen()
{
	stClient Client;
	vector<stClient> vClients = LoadClientsDataFromFile(ClientFile);
	double amount;

	cout << "Enter the account number you want to withdraw from: ";
	cin >> Client.AccountNumber;

	char Answer = 'n';
	if (FindClientByAccountNumber(Client.AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);

		cout << "\nEnter the amount you want to withdraw: ";
		cin >> amount;

		if (amount > Client.AccountBalance)
		{
			cout << "\nInsufficient balance! The current balance is: " << Client.AccountBalance << endl;
			return;
		}

		cout << "\nAre you sure you want to withdraw this amount from the account? (y/n): ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			for (stClient& C : vClients)
			{
				if (C.AccountNumber == Client.AccountNumber)
				{
					C.AccountBalance -= amount;
					break;
				}
			}

			SaveClientsDataToFile(ClientFile, vClients);

			cout << "\n\nAmount withdrawn successfully.\n";
			cout << "New balance: " << Client.AccountBalance - amount << endl;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << Client.AccountNumber << ") was NOT found!\n";
	}
}
void TotalBalancesScreen()
{
	stClient Client;
	vector<stClient> vClients = LoadClientsDataFromFile(ClientFile);

	double sum = 0;

	for (const stClient& C : vClients)
	{
		sum += C.AccountBalance;
	}

	cout << "================================================\n";
	cout << "           Total Amount in the Bank\n";
	cout << "================================================\n";
	cout << "Total Balance of All Accounts: " << sum << endl;
	cout << "================================================\n";
}



void GoBackTransActionMenu() {

	cout << "\nPress any key to go back to the Main Menu...";
	system("pause>0");
	ShowTransactionsMenuScreen();

}

void TransActionsList();


stUser ReadPermission(int  tGranted) {
	stUser P;
	cout << "Enter user name: ";
	getline(cin >> ws, P.UserName);
	cout << "Enter user name: ";
	getline(cin >> ws, P.PassWord);
	P.Granted = tGranted;
	return P;
}

string ConvertRecordToLineForUser(stUser permission, string Separator = "#//#") {
	string Line = "";
	Line += permission.UserName + Separator;
	Line += permission.PassWord + Separator;
	Line += to_string(permission.Granted);
	return Line;
}

stUser ConvertLineToRecordForUser(string Line, string Separator = "#//#")
{
	stUser Permission;
	vector<string> vPermission = SplitString(Line, Separator);
	Permission.UserName = vPermission[0];
	Permission.PassWord = vPermission[1];
	Permission.Granted = stoi(vPermission[2]);

	return Permission;
}
void PrintPermissionRecord(stUser Permission)
{

	cout << "User Name: " << Permission.UserName << endl;
	cout << "PassWord : " << Permission.PassWord << endl;
	cout << "Prmtions: " << Permission.Granted << endl;

}

void AddDataLineToFile_Permission(string FileName, string strDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);//
	if (MyFile.is_open())
	{
		MyFile << strDataLine << endl;
		MyFile.close();
	}
}

vector<stUser> LoadClientsDataFromFile_User(string FileName)
{
	vector<stUser> vPermission;
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			vPermission.push_back(ConvertLineToRecordForUser(Line));
		}
		MyFile.close();
	}

	return vPermission;

}







bool FindUserPermissionByUserName(string userName, vector<stUser> vUser, stUser& User)
{
	for (stUser& C : vUser)
	{
		if (C.UserName == userName)
		{
			User = C;
			return true;
		}
	}
	return false;
}
bool FindUserPermissionByUserNameAndPassword(string userName, string password, vector<stUser> vUser, stUser& User)
{
	for (stUser& C : vUser)
	{
		if (C.UserName == userName && C.PassWord == password)
		{
			User = C;
			return true;
		}
	}
	return false;
}

vector<stUser> SaveUserDataToFile(string FileName, vector<stUser> vUser)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out); // overwrite
	if (MyFile.is_open())
	{
		for (stUser& C : vUser)
		{
			if (!C.MarkForDelete)
			{
				MyFile << ConvertRecordToLineForUser(C) << endl;
			}
		}
		MyFile.close();
	}
	return  vUser;
}


void ShowManageUsersMenu() {
	system("cls");

	const string separator = "========================================";
	cout << separator << endl;
	cout << "         Manage Users Screen        " << endl;
	cout << separator << endl;
	cout << endl;
	cout << " [1] List Users." << endl;
	cout << " [2] Add New User." << endl;
	cout << " [3] Delete User." << endl;
	cout << " [4] Update User." << endl;
	cout << " [5] Find User." << endl;
	cout << " [6] Main Menue." << endl;
	cout << endl;

	cout << separator << endl;


}
short ReadNumberUserMenu() {
	short number = 0;
	cout << "Choose what do you want to do? [1 to 6]? ";
	while (!(cin >> number) || number < 1 || number >6) {
		cout << "Invalid Choice. Please enter a number between 1 and 6: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return number;
}
int GetPermissionValueFromNumber(int number) {
	switch (number) {
	case 1: return pShow;
	case 2: return pAdd;
	case 3: return pDelete;
	case 4: return pUpdate;
	case 5: return pFind;
	case 6: return pTransactions;
	case 7: return pManageUser;
	default: return 0;
	}
}

int ReadUserPermission() {
	string permissionQuestions[7] = {


   "Do you want to allow the user to SHOW data? ",
   "Do you want to allow the user to ADD new records? ",
   "Do you want to allow the user to DELETE records? ",
   "Do you want to allow the user to UPDATE existing records? ",
   "Do you want to allow the user to FIND or search for records? ",
   "Do you want to allow the user to perform TRANSACTIONS (like deposit/withdraw)? ",
   "Do you want to allow the user to MANAGE other USERS and their permissions? " };

	int sum = 0;
	for (int i = 0; i < 7; i++)
	{
		char choise;
		cout << permissionQuestions[i];
		cout << " ( y/n ): ";
		cin >> choise;
		if (tolower(choise) == 'y')
		{
			sum |= GetPermissionValueFromNumber(i + 1);
		}

	}

	return sum;
}
void PrintPermissionRecordForUser(const stUser& User) {

	if (User.Granted == -1 || User.Granted == 127) {
		cout << "All permissions";
		return;
	}

	vector<string> permissions;

	if (User.Granted & pShow) permissions.push_back("Show");
	if (User.Granted & pAdd) permissions.push_back("Add");
	if (User.Granted & pDelete) permissions.push_back("Delete");
	if (User.Granted & pUpdate) permissions.push_back("Update");
	if (User.Granted & pFind) permissions.push_back("Find");
	if (User.Granted & pTransactions) permissions.push_back("Transactions");
	if (User.Granted & pManageUser) permissions.push_back("Manage Users");

	if (permissions.empty()) {
		cout << "No permissions assigned";
		return;
	}

	for (size_t i = 0; i < permissions.size(); ++i) {
		cout << permissions[i];
		if (i != permissions.size() - 1) cout << ",";
	}
}

void PrintAllUserData(vector<stUser> &vUsers)
{
	cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ") User(s).\n";
	cout << "-----------------------------------------------------------------------------------\n";
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Permissions";
	cout << "\n-----------------------------------------------------------------------------------\n";
	for (stUser& user : vUsers)
	{
		cout << "| " << left << setw(15) << user.UserName;
		cout << "| " << left << setw(10) << user.PassWord;
		cout << "| " << left;PrintPermissionRecordForUser(user);
		cout << endl;
	}
	cout << "-----------------------------------------------------------------------------------\n";
}

void ShowUserList() {
	vector<stUser> vUser = LoadClientsDataFromFile_User(UserFile);
	PrintAllUserData(vUser);
}

void AddUserList() {

	stUser User;
	vector<stUser> vUser = LoadClientsDataFromFile_User(UserFile);
	char permitions = 'n';
	char KeepGoing = 'n';

	do
	{



		cout << "Enter a new username: ";
		getline(cin >> ws, User.UserName);

		while (FindUserPermissionByUserName(User.UserName, vUser, User))
		{
			cout << "\nThe username \"" << User.UserName << "\" already exists.\n";
			cout << "Please enter a different username: ";
			getline(cin >> ws, User.UserName);
		}

		cout << "Enter a passwors: ";
		getline(cin >> ws, User.PassWord);

		cout << "\n_________________________________________________\n";
		cout << "\n\nDo you want give all Permissions y/n: ";
		cin >> permitions;

		if (tolower(permitions) == 'y')
		{
			User.Granted = -1;
		}
		else
		{
			User.Granted = ReadUserPermission();
		}
		string line = ConvertRecordToLineForUser(User);
		AddDataLineToFile(UserFile, line);
		cout << "\n\n\nDo you want to Add more user y/n: ";
		cin >> KeepGoing;

	} while (tolower(KeepGoing) == 'y');

}

void DeleteUserByUserName(vector<stUser>& vUser) {
	stUser User;
	char Answer;

	cout << "\nEnter the username you want to delete: ";
	getline(cin >> ws, User.UserName);

	if (FindUserPermissionByUserName(User.UserName, vUser, User)) {

		cout << "\nUser found: [" << User.UserName << "]\n";
		cout << "Are you sure you want to delete this user? (y/n): ";
		cin >> Answer;

		if (tolower(Answer) == 'y') {
			for (stUser& U : vUser) {
				if (U.UserName == User.UserName) {
					U.MarkForDelete = true;
					break;
				}
			}

			SaveUserDataToFile(UserFile, vUser);
			cout << "\nThe user has been successfully deleted.\n";
		}
		else {
			cout << "\nDeletion cancelled.\n";
		}
	}
	else {
		cout << "\nUser with username [" << User.UserName << "] does not exist.\n";
	}
}

void DeleteUsretScreen() {
	vector<stUser> vUser = LoadClientsDataFromFile_User(UserFile);
	DeleteUserByUserName(vUser);

}

void UpdateUserScreen() {
	vector<stUser> vUser = LoadClientsDataFromFile_User(UserFile);
	stUser User;
	char Answer;

	cout << "\nEnter the username you want to update: ";
	getline(cin >> ws, User.UserName);

	if (FindUserPermissionByUserName(User.UserName, vUser, User)) {

		cout << "\nUser found: [" << User.UserName << "]\n";
		cout << "Are you sure you want to update this user? (y/n): ";
		cin >> Answer;

		if (tolower(Answer) == 'y') {

			for (stUser& C : vUser) {
				if (C.UserName == User.UserName) {

					cout << "\nEnter a new password: ";
					getline(cin >> ws, C.PassWord);

					cout << "Do you want to change the permissions? (y/n): ";
					cin >> Answer;

					if (tolower(Answer) == 'y') {
						C.Granted = ReadUserPermission();
					}

					cout << "\nUser [" << C.UserName << "] has been successfully updated.\n";
					PrintPermissionRecord(C);
					break;
				}
			}

			SaveUserDataToFile(UserFile, vUser);

		}
		else {
			cout << "\nUpdate cancelled.\n";
		}
	}
	else {
		cout << "\nUser with username [" << User.UserName << "] was not found.\n";
	}
}


void FindUserScreen() {
	stUser User;
	vector<stUser> vUser = LoadClientsDataFromFile_User(UserFile);

	cout << "\nEnter username to find: ";
	getline(cin >> ws, User.UserName);

	if (FindUserPermissionByUserName(User.UserName, vUser, User)) {
		cout << "\nUser found successfully.\n";
		cout << "-----------------------------------\n";
		cout << "Username     : " << User.UserName << endl;
		cout << "Password     : " << User.PassWord << endl;
		cout << "Permissions  : ";PrintPermissionRecordForUser(User);cout << endl;
		cout << "-----------------------------------\n";

	}
	else {
		cout << "\n❌ User not found.\n";
	}
}



void GoBackToUserMenu() {

	cout << "\nPress any key to go back to the Main Menu...";
	system("pause>0");
	ShowManageUsersMenu();

}

bool  PermitionFilter(stUser User, int Opration) {
	// enUser{ uShow = 1, uAdd = 2, uDelete = 3, uUpdate = 4, uFind = 5,uMainWindo=6 };
	if (Opration == 8) return true;
	if (User.Granted == -1) return true;
	if (User.Granted & GetPermissionValueFromNumber(Opration)) return true;

	return false;
}

void ShowDontHavePirmitionMasseg() {
	system("cls");
	cout << "________________________________________________________________________________\n\n";
	cout << "You do not have this permission. Please contact the admin for more access.\n\n";
	cout << "________________________________________________________________________________\n\n";
	system("pause>0");
}

void LogoutScreen() {


	cout << "______________________________\n\n";
	cout << "    Log out screen\n";
	cout << "______________________________\n\n";
	cout << "\nPress any key to go back to the Main Menu...";
	system("pause>0");
}
void LoginScreen() {

	system("cls");
	cout << "==============================================\n";
	cout << "                 Login Screen                 \n";
	cout << "==============================================\n\n";
}

stUser Login() {
	vector<stUser> vUser = LoadClientsDataFromFile_User(UserFile);
	stUser user;
	LoginScreen();

	cout << "Enter username: ";
	getline(cin >> ws, user.UserName);

	cout << "Enter password: ";
	getline(cin >> ws, user.PassWord);

	while (!FindUserPermissionByUserNameAndPassword(user.UserName, user.PassWord, vUser, user)) {
		LoginScreen();
		cout << "\nIncorrect username or password. Please try again.\n";
		cout << "Enter username: ";
		getline(cin >> ws, user.UserName);
		cout << "Enter password: ";
		getline(cin >> ws, user.PassWord);
	}

	cout << "\nLogin successful. Welcome, " << user.UserName << "!\n";
	return user;
}

void ManageUserList()
{
	ShowManageUsersMenu();
	bool keepGoing = true;

	while (keepGoing) {

		int num = ReadNumberUserMenu();
		enUser enNum = enUser(num);

		switch (enNum)
		{
		case uShow:
			system("cls");
			ShowUserList();
			GoBackToUserMenu();
			break;
		case uAdd:
			system("cls");
			AddUserList();
			GoBackToUserMenu();
			break;

		case uDelete:
			system("cls");
			DeleteUsretScreen();
			GoBackToUserMenu();
			break;
		case uUpdate:
			system("cls");
			UpdateUserScreen();
			GoBackToUserMenu();
			break;
		case uFind:
			system("cls");
			FindUserScreen();
			GoBackToUserMenu();
			break;
		case uMainWindo:
			system("cls");
			keepGoing = false;
			break;

		}

	}

}
void TransActionsList() {
	bool KeepGoing = true;
	ShowTransactionsMenuScreen();


	do
	{
		int num = ReadNumberTransActionsMenu();
		enTransActions T = enTransActions(num);


		switch (T)

		{
		case Deposit:
			system("Cls");
			PrintDepositList();
			DepositScreen();
			GoBackTransActionMenu();
			break;
		case Withdraw:
			system("Cls");
			WithdrawScreen();
			GoBackTransActionMenu();
			break;
		case TotalBalances:
			system("Cls");
			TotalBalancesScreen();
			GoBackTransActionMenu();
			break;
		case MainMenue:
			system("Cls");
			KeepGoing = false;


		}



	} while (KeepGoing);
}


void MainList()
{

	bool KeepGoing = true;
	stUser User = Login();
	ShowMainMenu();
	do
	{
		int num = ReadNumberMainMenu();
		enOpration enNum = enOpration(num);
		if (PermitionFilter(User, num)) {

			switch (enNum)
			{

			case Show:
				system("Cls");
				PrintClientsList();
				GoBackToMainMenu();
				break;

			case Add:
				system("Cls");
				AddClientList();
				GoBackToMainMenu();
				break;

			case Delete:

				system("Cls");
				DeleteClientList();
				GoBackToMainMenu();

				break;


			case Update:
				system("Cls");
				UpdateClientList();
				GoBackToMainMenu();

				break;

			case Find:
				system("Cls");
				FindClinetList();
				GoBackToMainMenu();
				break;
			case TransActions:
				system("Cls");
				TransActionsList();
				ShowMainMenu();
				break;
			case ManageUser:
				system("Cls");
				ManageUserList();
				ShowMainMenu();
				break;
			case Logout:
				system("Cls");
				User = Login();
				ShowMainMenu();
				break;
			}

		}
		else {

			ShowDontHavePirmitionMasseg();
			system("Cls");
			ShowMainMenu();
		}


	} while (KeepGoing);

}

//
void InitializeClientsFile()
{
	const string FileName = ClientFile;

	// Step 1: Ensure the file exists
	fstream MyFile(FileName, ios::in);
	if (MyFile.fail())
	{
		MyFile.clear();
		MyFile.open(FileName, ios::out);
		MyFile.close();

	}
	else
	{
		MyFile.close();
	}

	// Step 2: Load existing clients
	vector<stClient> clients = LoadClientsDataFromFile(ClientFile);

	// Step 3: If file is empty, add default clients
	if (clients.empty())
	{


		vector<stClient> defaultClients = {

   {"A101", "1234", "Omar Hassan", "07951453456", 15230.75},
   {"A102", "2345", "Ahmad Khaled", "07849545621", 3200.00},
   {"A103", "3456", "Sara Mahmoud", "07765821098", 815.40},
   {"A104", "4567", "Yousef Adel", "07985575432", 48750.00},
   {"A105", "5678", "Mona Fares", "07872561432", 9820.25},
   {"A106", "6789", "Hala Ziad", "07764543901", 15760.90},
   {"A107", "7890", "Khaled Rami", "07945318874", 2300.00},
   {"A108", "8901", "Nour Ali", "0786654321", 68450.10},
   {"A109", "9012", "Mohammad Fares", "079598376123", 2730.80},
   {"A110", "1122", "Rana Hassan ", "07855632671", 14300.00},
   {"A111", "2233", "Layla Nasser", "07792501834", 39200.45},
   {"A112", "3344", "Sami Ibrahim", "07815109078", 550.00},
   {"A113", "4455", "Nadia Wael", "07943154890", 12980.60},
   {"A114", "5566", "Firas Adel", "07863535781", 7600.00},
   {"A115", "6677", "Alaa Mazen", "07785325059", 20890.30},
   {"A116", "7788", "Rania Fadi", "0789640332", 945.75},
   {"A117", "8899", "Zaid Omar ", "0791346557", 35800.20},
   {"A118", "9900", "Hussein Tariq", "07826598765", 4100.50},
   {"A119", "1357", "Mariam Khaled", "07955567123", 15400.10},
   {"A120", "2468", "Ola Mahmoud ", "07795985776", 8720.00}
		};


		for (const stClient& c : defaultClients)
		{
			AddDataLineToFile(ClientFile, ConvertRecordToLine(c));
		}


	}

}
void InitializeUserFile()
{
	const string FileName = UserFile;

	// Step 1: Ensure the file exists
	fstream MyFile(FileName, ios::in);
	if (MyFile.fail())
	{
		MyFile.clear();
		MyFile.open(FileName, ios::out);
		MyFile.close();

	}
	else
	{
		MyFile.close();
	}

	// Step 2: Load existing clients
	vector<stUser> clients = LoadClientsDataFromFile_User(FileName);

	// Step 3: If file is empty, add default clients
	if (clients.empty())
	{
		vector<stUser> defaultClients = { {"admin", "0000",  -1 } };


		for (const stUser& c : defaultClients)
		{
			AddDataLineToFile(UserFile, ConvertRecordToLineForUser(c));
		}
	}

}
int main()
{
	//User name: admin
	//Password: 0000
	InitializeClientsFile();
	InitializeUserFile();

	MainList();

}