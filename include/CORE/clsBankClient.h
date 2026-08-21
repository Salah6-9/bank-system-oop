#pragma once
#include <iostream>
#include "../Utilities/MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"
#include "../Utilities/MyLibrary/modules/MyString/MyStringOOP/clsString.h"
#include "../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
// #include "../Utilities/MyLibrary/modules/MyFile.h"
#include "../CORE/clsPerson.h"
#include "../Utilities/MyLibrary/MyLib.h"
#include <ctime>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>
#include "../CORE/BankSystemConfig.h"
#include "../CORE/Global.h"
class clsBankClient : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 3
    };
    enMode _Mode;

    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkToDelete = false;

    static clsBankClient _ConvertLinetoClientObject(string line, string delm = "#//#")
    {
        vector<string> splitedValue = clsString::SplitEachWordInString(line, delm);
        if (splitedValue.size() < 7)
        {
            return _GetEmptyClientObject();
        }
        return clsBankClient(enMode::UpdateMode, splitedValue[0], splitedValue[1],
                             splitedValue[2], splitedValue[3],
                             splitedValue[4], splitedValue[5], stod(splitedValue[6]));
    }

    static string _ConvertClientObjectToLine(clsBankClient clsClien, string delm = "#//#")
    {

        string line = "";
        line += clsClien.GetFirstName() + delm;
        line += clsClien.GetLastName() + delm;
        line += clsClien.GetEmail() + delm;
        line += clsClien.GetPhone() + delm;
        line += clsClien._AccountNumber + delm;
        line += clsClien._PinCode + delm;
        line += to_string(clsClien._AccountBalance);

        return line;
    }

    static void _SaveClientsDataToFile(vector<clsBankClient> &vClients)
    {

        fstream MyFile;
        MyFile.open(BankSystemConfig::ClientFileName, ios::out); // Overwrite Mode
        if (MyFile.is_open())
        {
            string DataLine;
            for (clsBankClient &c : vClients)
            {
                if (!c._MarkToDelete)
                {

                    DataLine = _ConvertClientObjectToLine(c);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }

    void _AddDataLineToFile(string stDataLine)
    {
        fstream MyFile;
        MyFile.open(BankSystemConfig::ClientFileName, ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    void _Update()
    {
        vector<clsBankClient> _vClient = _LoadClientsDataFromFile();

        for (clsBankClient &c : _vClient)
        {
            if (c._AccountNumber == GetAccountNumber())
            {
                c = *this;
                break;
            }
        }
        _SaveClientsDataToFile(_vClient);
    }

    static vector<clsBankClient> _LoadClientsDataFromFile()
    {

        vector<clsBankClient> vClients;
        fstream MyFile;
        MyFile.open(BankSystemConfig::ClientFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            int i = 0;
            while (getline(MyFile, Line))
            {
                if (clsString::TrimSpaces(Line).empty())
                    continue;
                clsBankClient c = _ConvertLinetoClientObject(Line, "#//#");
                if (!(c._Mode == enMode::EmptyMode))
                    vClients.push_back(c);

                i++;
            }
        }
        MyFile.close();

        return vClients;
    }

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    //========================= Add New =========================

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }

    //============================ListClient ==============================================

    static void _PrintClientRecordLine(clsBankClient Client)
    {

        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << Client.GetFullName();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << Client._AccountNumber;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << Client.GetPhone();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << Client.GetEmail();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << Client._PinCode;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << Client._AccountBalance;
    }

public:
    clsBankClient(enMode Mode, string FirstName, string LastName, string Email,
                  string Phone, string AccNbr, string PinCode,
                  float Balance)
        : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccNbr;
        _PinCode = PinCode;
        _AccountBalance = Balance;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    string GetAccountNumber() const { return _AccountNumber; }
    string GetPinCode() const { return _PinCode; }
    float GetAccountBalance() const { return _AccountBalance; }

    void SetAccountNumber(string AccNbr) { _AccountNumber = AccNbr; }
    void SetPinCode(string Pin) { _PinCode = Pin; }
    void SetAccountBalance(float AccBlc) { _AccountBalance = AccBlc; }

    void Print()
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << GetFirstName();
        cout << "\nLastName    : " << GetLastName();
        cout << "\nFull Name   : " << GetFullName();
        cout << "\nEmail       : " << GetEmail();
        cout << "\nPhone       : " << GetPhone();
        cout << "\nAcc. Number : " << _AccountNumber;
        cout << "\nPassword    : " << _PinCode;
        cout << "\nBalance     : " << _AccountBalance;
        cout << "\n___________________\n";
    }

    static clsBankClient Find(string accountNbr)
    {
        fstream MyFile;
        MyFile.open(BankSystemConfig::ClientFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client._AccountNumber == accountNbr)
                {
                    MyFile.close();
                    return Client;
                }
            }
            MyFile.close();
        }
        return _GetEmptyClientObject();
    }
    static clsBankClient Find(string accountNbr, string Pin)
    {
        fstream MyFile;
        MyFile.open(BankSystemConfig::ClientFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if ((Client._AccountNumber == accountNbr) && (Client._PinCode == Pin))
                {
                    MyFile.close();
                    return Client;
                }
            }
            MyFile.close();
        }
        return _GetEmptyClientObject();
    }

    static bool IsClientExist(string AccNbr)
    {
        clsBankClient C = Find(AccNbr);
        return (!C.IsEmpty());
    }
    //========================= Update =========================
    enum enSaveResults
    {
        svFaildEmbtyObject = 0,
        svFaildAccountNumberExists = 1,
        svSucceeded = 2,
        svCanceled = 3
    };
    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
            return enSaveResults::svFaildEmbtyObject;
        case enMode::UpdateMode:
            _Update();
            return enSaveResults::svSucceeded;
        case enMode::AddNewMode:
            if (IsClientExist(_AccountNumber))
            {

                return enSaveResults::svFaildAccountNumberExists;
            }
            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

        default:
            return enSaveResults::svFaildEmbtyObject;
        }
    }

    static void ReadClientInfo(clsBankClient &object)
    {
        object.SetFirstName(clsInputValidate::ReadString("Please Enter the New First Name: "));

        object.SetLastName(clsInputValidate::ReadString("Please Enter the New Last Name: "));

        object.SetPhone(clsInputValidate::ReadString("Please Enter the New Phone : "));

        object.SetEmail(clsInputValidate::ReadString("Please Enter the New Email : "));

        object.SetPinCode(clsInputValidate::ReadString("Please Enter the New Pin Code: "));

        object.SetAccountBalance(clsInputValidate::ReadPositiveDbleNumber("Please Enter the New Balance: "));
    }

    void UpdateThisClient()
    {

        clsBankClient Client = *this;
        Client.Print();
        cout << "Update Client Info\n";
        cout << "========================\n";

        ReadClientInfo(Client);
        *this = Client;
        Save();
    }
    static void UpdateClient()
    {
        string AccNbr;
        do
        {

            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
        } while (!IsClientExist(AccNbr));

        clsBankClient Client = Find(AccNbr);
        Client.Print();
        cout << "Update Client Info\n";
        cout << "========================\n";

        ReadClientInfo(Client);

        Client.Save();
    }

    //========================= Add New =========================
    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }

    static clsBankClient AddNewClient()
    {
        string AccNbr;
        bool ClientExist;
        do
        {
            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
            ClientExist = IsClientExist(AccNbr);
            if (ClientExist)
                cout << "\nAccount Number Is Already Userd, Choose another one: ";
        } while (ClientExist);

        cout << "Add Client \n";
        cout << "========================\n";

        clsBankClient NewClient = GetAddNewClientObject(AccNbr);

        ReadClientInfo(NewClient);
        NewClient.Save();
        return NewClient;
    }
    //========================= Delete Client =========================

    bool Delete()
    {

        bool IsDelete = false;
        vector<clsBankClient> _vClients = _LoadClientsDataFromFile();
        for (clsBankClient &c : _vClients)
        {
            if (c._AccountNumber == GetAccountNumber())
            {
                c._MarkToDelete = true;
                IsDelete = true;
                break;
            }
        }
        if (IsDelete)
        {
            _SaveClientsDataToFile(_vClients);
            *this = _GetEmptyClientObject();
        }
        return (IsDelete);
    }
    void DeleteThisClient()
    {

        clsBankClient Client = *this;
        Client.Print();
        cout << "Delete Client \n";
        cout << "========================\n";
        clsBankClient CurrentClient = Find(Client._AccountNumber);
        if (CurrentClient.IsEmpty())
        {
            cout << "\nThe Client Does Not Exist in File";
            return;
        }
        CurrentClient.Print();

        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentClient.Delete())
            {

                cout << "The client are deleted ";
                CurrentClient.Print();
            }
            else
            {
                cout << "The Delete Operation are faild ";
            }
        }
    }

    static void DeleteClient()
    {
        string AccNbr = "";
        do
        {

            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
        } while (!IsClientExist(AccNbr));

        clsBankClient CurrentClient = Find(AccNbr);
        CurrentClient.Print();
        cout << "Delete Client \n";
        cout << "========================\n";

        CurrentClient.Print();
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentClient.Delete())
            {

                cout << "The client are deleted ";
                CurrentClient.Print();
            }
            else
            {

                cout << "The Delete Operation are canceld ";
            }
        }
    }
    //============================ListClient ==============================================
    static vector<clsBankClient> GetClientsList()
    {
        return _LoadClientsDataFromFile();
    }

    static void ShowClientsList()
    {

        vector<clsBankClient> vClients = clsBankClient::GetClientsList();

        // cout << "\n\t\t\t\t\tClient List" << clsUtil::RED << " (" << clsUtil::YELLOW << vClients.size() << clsUtil::RED << ") "
        //  << clsUtil::RESET << "Client(s).";

        cout << clsUtil::YELLOW << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;

        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(15) << "Account Number";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(20) << "Client Name";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(12) << "Phone";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(20) << "Email";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "Pin Code";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(12) << "Balance";
        cout << clsUtil::YELLOW << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;

        if (vClients.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (clsBankClient Client : vClients)
            {

                _PrintClientRecordLine(Client);
                cout << endl;
            }

        cout << clsUtil::YELLOW << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;
        cout << clsUtil::YELLOW << "\n_______________________________________________________";
        cout << "_________________________________________\n";
        double TotalBalances = GetTotalBalances();
        cout << "\t\t\t\t Total Balances =" << TotalBalances << endl;
        cout << "\t\t\t\t  (" << clsUtil::NumberToText(TotalBalances) << ") " << endl;
    }

    static double GetTotalBalances()
    {
        vector<clsBankClient> vClients = GetClientsList();
        double TotalBalance = 0;
        for (clsBankClient &Client : vClients)
        {
            TotalBalance += Client._AccountBalance;
        }
        return TotalBalance;
    }

    void Deposit(double Amount)
    {
        _AccountBalance += Amount;
        Save();
    }
    bool Withdraw(double Amount)
    {
        if (Amount <= _AccountBalance)
        {

            _AccountBalance -= Amount;
            Save();
            return true;
        }
        else
        {
            return false;
        }
    }

    bool Transfer(clsBankClient &ClientTo, double Amount)
    {
        if (Amount > GetAccountBalance())
        {
            return false;
        }

        Withdraw(Amount);
        ClientTo.Deposit(Amount);
        RegisterTransfer(ClientTo,Amount);

        return true;
    }
    struct stTransferLogRecord
    {
        string DateTime;
        string FromAccountNumber;
        string ToAccountNumber;
        double Amount;
        double FromAccountBalance;
        double ToAccountBalance;
        string UserName;
    };

    static stTransferLogRecord _ConvertTransferLogLinetoRecord(const string &line, const string &delm = "#//#")
    {
        vector<string> splitedValue = clsString::SplitEachWordInString(line, delm);
        if (splitedValue.size() < 7)
        {
            cout << "The Line is Wrong";
        }
        stTransferLogRecord TransferLog;
        TransferLog.DateTime = splitedValue[0];
        TransferLog.FromAccountNumber = splitedValue[1];
        TransferLog.ToAccountNumber = splitedValue[2];
        TransferLog.Amount = stod(splitedValue[3]);
        TransferLog.FromAccountBalance = stod(splitedValue[4]);
        TransferLog.ToAccountBalance = stod(splitedValue[5]);
        TransferLog.UserName = splitedValue[6];
        return TransferLog;
    }

    static vector<stTransferLogRecord> GetTransferLogRecord()
    {

        vector<stTransferLogRecord> vTransferLogRecord;
        fstream MyFile;
        MyFile.open(BankSystemConfig::TransferLogFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            stTransferLogRecord TransferLog;
            while (getline(MyFile, Line))
            {
                if (clsString::TrimSpaces(Line).empty())
                    continue;
                TransferLog = _ConvertTransferLogLinetoRecord(Line);
                vTransferLogRecord.push_back(TransferLog);
            }
            MyFile.close();
        }

        return vTransferLogRecord;
    }

    string _PrepareTransferLogLine(const clsBankClient &ClientTo, double Amount,const string& delm = "#//#") const
    {
        string line = "";
        line += clsDate::GetSystemDateTimeString() + delm;
        line += GetAccountNumber() + delm;
        line += ClientTo.GetAccountNumber() + delm;
        line += to_string(Amount) + delm;
        line += to_string(GetAccountBalance()) + delm;
        line += to_string(ClientTo.GetAccountBalance()) + delm;
        line += CurrentUser.GetUserName();

        return line;
    }
    void RegisterTransfer(const clsBankClient &ClientTo, double Amount,const string& delm = "#//#")
    {
        string DataLine = _PrepareTransferLogLine(ClientTo, Amount, delm);
        MyFile::AddDataLineToFile(DataLine, BankSystemConfig::TransferLogFileName);

    }
};
