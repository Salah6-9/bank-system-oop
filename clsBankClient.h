#pragma once
#include <iostream>
#include "../../../MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"
#include "../../../MyLibrary/modules/MyString/MyStringOOP/clsString.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"
#include "clsPerson.h"
#include "../../../MyLibrary/MyLib.h"

#include <ctime>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>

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

    static void _SaveClientsDataToFile(vector<clsBankClient> &vClients, string ClientFileName)
    {

        fstream MyFile;
        MyFile.open(ClientFileName, ios::out); // Overwrite Mode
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

    void _AddDataLineToFile(string stDataLine, string ClientFileName)
    {
        fstream MyFile;
        MyFile.open(ClientFileName, ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    void _Update(string ClientFileName)
    {
        vector<clsBankClient> _vClient = _LoadClientsDataFromFile(ClientFileName);

        for (clsBankClient &c : _vClient)
        {
            if (c._AccountNumber == GetAccountNumber())
            {
                c = *this;
                break;
            }
        }
        _SaveClientsDataToFile(_vClient, ClientFileName);
    }

    static vector<clsBankClient> _LoadClientsDataFromFile(string ClientFileName)
    {

        vector<clsBankClient> vClients;
        fstream MyFile;
        MyFile.open(ClientFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            int i = 0;
            while (getline(MyFile, Line))
            {
                if (MyLib::TrimSpaces(Line).empty())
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

    void _AddNew(string ClientFileName)
    {
        _AddDataLineToFile(_ConvertClientObjectToLine(*this), ClientFileName);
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

    static clsBankClient Find(string accountNbr, string ClinetFileName)
    {
        fstream MyFile;
        MyFile.open(ClinetFileName, ios::in);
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
    static clsBankClient Find(string accountNbr, string Pin, string ClinetFileName)
    {
        fstream MyFile;
        MyFile.open(ClinetFileName, ios::in);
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

    static bool IsClientExist(string AccNbr, string ClientFileName)
    {
        clsBankClient C = Find(AccNbr, ClientFileName);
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
    enSaveResults Save(string ClientFileName)
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
            return enSaveResults::svFaildEmbtyObject;
        case enMode::UpdateMode:
            _Update(ClientFileName);
            return enSaveResults::svSucceeded;
        case enMode::AddNewMode:
            if (IsClientExist(_AccountNumber, ClientFileName))
            {

                return enSaveResults::svFaildAccountNumberExists;
            }
            else
            {
                _AddNew(ClientFileName);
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

    void UpdateClient()
    {

        clsBankClient Client = *this;
        Client.Print();
        cout << "Update Client Info\n";
        cout << "========================\n";

        ReadClientInfo(Client);
        *this = Client;
        Save("Clients.txt");
    }
    static void UpdateClient(string ClientFileName)
    {
        string AccNbr;
        do
        {

            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
        } while (!IsClientExist(AccNbr, ClientFileName));

        clsBankClient Client = Find(AccNbr, ClientFileName);
        Client.Print();
        cout << "Update Client Info\n";
        cout << "========================\n";

        ReadClientInfo(Client);

        Client.Save(ClientFileName);
    }

    //========================= Add New =========================
    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }

    static clsBankClient AddNewClient(string ClientFileName)
    {
        string AccNbr;
        bool ClientExist;
        do
        {
            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
            ClientExist = IsClientExist(AccNbr, ClientFileName);
            if (ClientExist)
                cout << "\nAccount Number Is Already Userd, Choose another one: ";
        } while (ClientExist);

        cout << "Add Client \n";
        cout << "========================\n";

        clsBankClient NewClient = GetAddNewClientObject(AccNbr);

        ReadClientInfo(NewClient);
        NewClient.Save(ClientFileName);
        return NewClient;
    }
    //========================= Delete Client =========================

    bool Delete(string ClientFileName)
    {

        bool IsDelete = false;
        vector<clsBankClient> _vClients = _LoadClientsDataFromFile(ClientFileName);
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
            _SaveClientsDataToFile(_vClients, ClientFileName);
            *this = _GetEmptyClientObject();
        }
        return (IsDelete);
    }
    void DeleteClient()
    {

        clsBankClient Client = *this;
        Client.Print();
        cout << "Delete Client \n";
        cout << "========================\n";
        clsBankClient CurrentClient = Find(Client._AccountNumber, "Clients.txt");
        if (CurrentClient.IsEmpty())
        {
            cout << "\nThe Client Does Not Exist in File";
            return;
        }
        CurrentClient.Print();

        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentClient.Delete("Clients.txt"))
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

    static void DeleteClient(string ClientFileName)
    {
        string AccNbr = "";
        do
        {

            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
        } while (!IsClientExist(AccNbr, ClientFileName));

        clsBankClient CurrentClient = Find(AccNbr, ClientFileName);
        CurrentClient.Print();
        cout << "Delete Client \n";
        cout << "========================\n";

        CurrentClient.Print();
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentClient.Delete(ClientFileName))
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
    static vector<clsBankClient> GetClientsList(string ClientFileName)
    {
        return _LoadClientsDataFromFile(ClientFileName);
    }

    static void ShowClientsList(string ClientFileName)
    {

        vector<clsBankClient> vClients = clsBankClient::GetClientsList(ClientFileName);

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
        double TotalBalances = GetTotalBalances(ClientFileName);
        cout << "\t\t\t\t Total Balances =" << TotalBalances << endl;
        cout << "\t\t\t\t  (" << clsUtil::NumberToText(TotalBalances) << ") " << endl;
    }

    static double GetTotalBalances(string ClientFileName)
    {
        vector<clsBankClient> vClients = GetClientsList(ClientFileName);
        double TotalBalance = 0;
        for (clsBankClient &Client : vClients)
        {
            TotalBalance += Client._AccountBalance;
        }
        return TotalBalance;
    }

    void Deposit(double Amount, string ClientFileName)
    {
        _AccountBalance += Amount;
        Save(ClientFileName);
    }
    bool Withdraw(double Amount, string ClientFileName)
    {
        if (Amount <= _AccountBalance)
        {

            _AccountBalance -= Amount;
            Save(ClientFileName);
            return true;
        }
        else
        {
            return false;
        }
    }
};
