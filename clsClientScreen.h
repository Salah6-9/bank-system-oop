#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsClientScreen : protected clsScreen
{
protected:
    static void _PrintClient(const clsBankClient& Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.GetFirstName();
        cout << "\nLastName    : " << Client.GetLastName();
        cout << "\nFull Name   : " << Client.GetFullName();
        cout << "\nEmail       : " << Client.GetEmail();
        cout << "\nPhone       : " << Client.GetPhone();
        cout << "\nAcc. Number : " << Client.GetAccountNumber();
        cout << "\nPassword    : " << Client.GetPinCode();
        cout << "\nBalance     : " << Client.GetAccountBalance();
        cout << "\n___________________\n";
    }

    static string _ReadExistingAccountNumber(const string& ClientFileName)
    {
        string AccNbr;
        do {
            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
            if (!clsBankClient::IsClientExist(AccNbr, ClientFileName))
                cout << "\nThere is no client with this Account Number!\n";
        } while (!clsBankClient::IsClientExist(AccNbr, ClientFileName));
        return AccNbr;
    }

    static string _ReadNewAccountNumber(const string& ClientFileName)
    {
        string AccNbr;
        do {
            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
            if (clsBankClient::IsClientExist(AccNbr, ClientFileName))
                cout << "\nAccount Number Is Already Used, Choose another one: ";
        } while (clsBankClient::IsClientExist(AccNbr, ClientFileName));
        return AccNbr;
    }

    static void _ReadClientInfo(clsBankClient& Client)
    {
        Client.SetFirstName(clsInputValidate::ReadString("Please Enter First Name: "));
        Client.SetLastName(clsInputValidate::ReadString("Please Enter Last Name: "));
        Client.SetPhone(clsInputValidate::ReadString("Please Enter Phone : "));
        Client.SetEmail(clsInputValidate::ReadString("Please Enter Email : "));
        Client.SetPinCode(clsInputValidate::ReadString("Please Enter Pin Code: "));
        Client.SetAccountBalance(clsInputValidate::ReadPositiveDbleNumber("Please Enter Balance: "));
    }
};