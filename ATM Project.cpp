
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <conio.h>
#include<cmath>

using namespace std;
void ShowMainMenueATM();
void showScreenQuickDraw();

const string ClientsFileName = "C:\\Users\\abdel\\Decuments\\MyLib\\ATM Project\\Project Benk Extension\\MyFile.txt";
enum OptionATM { eQuickDrawe =1 , eNormalWithDraw , eDeposit , eCheckBalance , eLogout };
struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;


};
sClient CurrentClient;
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

        S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
    }

    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
    }

    return vString;

}
sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{

    sClient Client;
    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);//cast string to double


    return Client;

}
bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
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

            Client = ConvertLinetoRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }


            vClients.push_back(Client);
        }

        MyFile.close();

    }

    return false;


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

}vector <sClient> LoadCleintsDataFromFile(string FileName)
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

            Client = ConvertLinetoRecord(Line);

            vClients.push_back(Client);
        }

        MyFile.close();

    }

    return vClients;

}
bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{

    for (sClient C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }

    }
    return false;

}
vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{

    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {

        for (sClient C : vClients)
        {

            if (C.MarkForDelete == false)
            {
                //we only write records that are not marked for delete.  
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;

            }

        }

        MyFile.close();

    }

    return vClients;

}
void GoBackToTransactionsMenue()
{
    cout << "\n\nPress any key to go back to Transactions Menue...";
    _getch();
    ShowMainMenueATM();

}
int ReadNumber(string message) {
    int Number = 0;
    cout << message;
    cin >> Number;
    return Number;
}
bool checkIfBalnceSufcientForWithDraw(int WithDrawNumber )
{
   
    return (WithDrawNumber <= CurrentClient.AccountBalance);
}
bool FindUserByUserNameAndPassword(string UserName, string Password, sClient& User)
{
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    for (sClient& Users : vClients)
    {

        if ((Users.AccountNumber == UserName) && (Users.PinCode == Password))
        {
            User = Users;
            return true;
        }

    }
    return false;
}
 short returnOpetion(short WithdrawNumber)
{
     switch (WithdrawNumber)
     {
     case 1 :
         return 20;
         break;
     case 2:
         return 50;
         break;
     case 3:
         return 100;
         break;
     case 4:
         return 200;
         break;
     case 5:
         return 400;
         break;
     case 6:
         return 600;
         break;
     case 7:
         return 800;
         break;
     case 8:
         return 1000;
         break;
   
     }
}
void QuickDraw()
{
    char Answer = 'n';

    cout << "your Balnce is : " << CurrentClient.AccountBalance << endl;
    short  WithdrawNumber = ReadNumber("choose What to withdraw from [1] to [8] : ");
    if (WithdrawNumber == 9)
    {
        ShowMainMenueATM();
        return;

    }
  int  Withdraw =  returnOpetion(WithdrawNumber);
 
    while (!checkIfBalnceSufcientForWithDraw(Withdraw))
    {
       
        cout << "The amount exceeds your balance , Make anther choise \n";
        cout << "Press any key to continue \n";
        _getch();
        showScreenQuickDraw();
    }
    cout << "are you sure do you want perform this transctionnnnnnnnn y/n ? ";
    cin >> Answer;
    if (Answer != 'y' && Answer != 'Y')
        return;
    CurrentClient.AccountBalance -= Withdraw;

    cout << "Done Successfully , New Balance is : " << CurrentClient.AccountBalance;
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == CurrentClient.AccountNumber)
        {
            C.AccountBalance = CurrentClient.AccountBalance;
        }
    }
    vClients = SaveCleintsDataToFile(ClientsFileName, vClients);
}
void NormalWithdraw()
{
    char Answer = 'Y';
    int Withdraw = ReadNumber("Enter an amount multiple of 5's ? ");
    short RighWithdarw = (Withdraw % 5);
    while ((RighWithdarw != 0) || (Withdraw < 5))
    {
        Withdraw = ReadNumber("Enter an amount multiple of 5's ? ");
        RighWithdarw = (Withdraw % 5);
    }
    while (!checkIfBalnceSufcientForWithDraw(Withdraw))
    {

        cout << "The amount exceeds your balance , Make anther choise \n";
        cout << "Press any key to continue \n";
        _getch();
        system("cls");
        NormalWithdraw();
    }
    cout << "are you sure do you want perfrom this transaction? y/n ? ";
    cin >> Answer;
    if (Answer != 'Y' &&  Answer != 'y')
        return;
    CurrentClient.AccountBalance -= Withdraw;

    cout << "Done Successfully , New Balance is : " << CurrentClient.AccountBalance;
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == CurrentClient.AccountNumber)
        {
            C.AccountBalance = CurrentClient.AccountBalance;
        }
    }
    vClients = SaveCleintsDataToFile(ClientsFileName, vClients);
}
void  Deposit()
{
    char Answer = 'Y';
    int Deposit = ReadNumber("Enter a positive deposit amount ? ");
    cout << "are you sure do you want perform this transction y/n ? ";
    cin >> Answer;
    if (Answer != 'y' && Answer != 'Y')
        return;
    CurrentClient.AccountBalance += Deposit;

    cout << "Done Successfully , New Balance is : " << CurrentClient.AccountBalance;
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == CurrentClient.AccountNumber)
        {
            C.AccountBalance = CurrentClient.AccountBalance;
        }
    }
    vClients = SaveCleintsDataToFile(ClientsFileName, vClients);
}
void Balance()
{
    cout << "Your Balance is : " << CurrentClient.AccountBalance << endl;
}
void showScreenQuickDraw()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\tQuick withDraw\n";
    cout << "===========================================\n";
    cout << "\t[1]20\t[2]50\n";
    cout << "\t[3]100\t[4]200\n";
    cout << "\t[5]400\t[6]600\n";
    cout << "\t[7]800\t[8]1000\n";
    cout << "\t[9]Exit\n";
    cout << "==================================\n";
    QuickDraw();
}

void ShowScreenNormalWithdraw()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t Normal withDraw\n";
    cout << "===========================================\n";
    NormalWithdraw();
}
void ShowScreenDeposit()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\tDeposit \n";
    cout << "===========================================\n";
    Deposit();
}
void  showScreenBalance()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\tDeposit \n";
    cout << "===========================================\n";
    Balance();
}
void LoginSecreen()
{
    system("cls");
    string UserName, Password;
  
    bool LoginFaild = false;
    do
    {
        if (LoginFaild)
        {
            cout << "Invaild username / Password !\n";
        }
        cout << "Enter UserName\n ";
        cin >> UserName;
        cout << "Enter Password\n";
        cin >> Password;
      
        LoginFaild = (!FindUserByUserNameAndPassword(UserName, Password, CurrentClient));
      
    } while (LoginFaild);
    
    system("cls");
    ShowMainMenueATM();
}
void  PerfromAtmMainMenueATM(OptionATM Option)
{
    switch (Option)
    {
    case OptionATM::eQuickDrawe:
        showScreenQuickDraw();
        GoBackToTransactionsMenue();
    case OptionATM::eNormalWithDraw:
        ShowScreenNormalWithdraw();
        GoBackToTransactionsMenue();
    case OptionATM::eDeposit:
        ShowScreenDeposit();
        GoBackToTransactionsMenue();
    case OptionATM::eCheckBalance:
        showScreenBalance();
        GoBackToTransactionsMenue();
    case OptionATM::eLogout:
        LoginSecreen();
    }
}
short ReadChoise()
{
    short Choise = 0; 
    cout << "choose What do you want to do [ 1 / 5 ] : ";
    cin >> Choise;
    return (Choise);
}
void ShowMainMenueATM()
{
    system("cls");


    cout << "===========================================\n";
    cout << "\t\t ATM Main Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Quick Withdrawt.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===========================================\n";
    PerfromAtmMainMenueATM((OptionATM)ReadChoise());
}
int main()
{
    LoginSecreen();
}