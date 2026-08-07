#include <iostream>
#include "../../../MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"
#include "../../../MyLibrary/modules/MyString/MyStringOOP/clsString.h"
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
        UpdateMode = 1
    };
    enMode _Mode;

    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;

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

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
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
        cout << "\nFull Name   : " << FullName();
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
};
