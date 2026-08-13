#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include <iomanip>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsFindClientScreen : protected clsScreen
{

private:
    static void _PrintClient(const clsBankClient &Client)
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

public:
    static void ShowFindClientScreen(string ClientFileName)
    {
        _DrawScreenHeader("Find Client Screen");
        string AccNbr;
        bool ClientExist;
        do
        {
            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
            ClientExist = clsBankClient::IsClientExist(AccNbr, ClientFileName);
            if (!ClientExist)
                cout << "\nThere is No use Whith this Account Number: ";
        } while (!ClientExist);

        clsBankClient Client = clsBankClient::Find(AccNbr, ClientFileName);
        if (!Client.IsEmpty())
        {
            cout << "\nClient Found :-)\n";
            _PrintClient(Client);
        }
        else
        {
            cout << "\nClient Not  Found :-)\n";
        }
    }
};