#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include <iomanip>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsDeleteClientScreen : protected clsScreen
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
    static void ShowDeleteClientScreen(string ClientFileName)
    {
        _DrawScreenHeader("\t Delete Screen");
        string AccNbr = "";
        do
        {

            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
        } while (!clsBankClient::IsClientExist(AccNbr, ClientFileName));

        clsBankClient CurrentClient = clsBankClient::Find(AccNbr, ClientFileName);
        _PrintClient(CurrentClient);
        cout << "Delete Client \n";
        cout << "========================\n";

        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentClient.Delete(ClientFileName))
            {

                cout << "The Client Deleted Successfully :-) ";
                _PrintClient(CurrentClient);
            }
            else
            {

                cout << "The Delete Operation are canceld ";
            }
        }
    }
};