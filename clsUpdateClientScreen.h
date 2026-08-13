#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include <iomanip>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsUpdateClientScreen : protected clsScreen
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
    static void _ReadClientInfo(clsBankClient &object)
    {
        object.SetFirstName(clsInputValidate::ReadString("Please Enter the New First Name: "));

        object.SetLastName(clsInputValidate::ReadString("Please Enter the New Last Name: "));

        object.SetPhone(clsInputValidate::ReadString("Please Enter the New Phone : "));

        object.SetEmail(clsInputValidate::ReadString("Please Enter the New Email : "));

        object.SetPinCode(clsInputValidate::ReadString("Please Enter the New Pin Code: "));

        object.SetAccountBalance(clsInputValidate::ReadPositiveDbleNumber("Please Enter the New Balance: "));
    }

public:
    static void ShowUpdateClientScreen(string ClientFileName)
    {
        _DrawScreenHeader("Update Client Screen");
        string AccNbr="";
        do
        {

            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
        } while (!clsBankClient::IsClientExist(AccNbr, ClientFileName));

        clsBankClient Client = clsBankClient::Find(AccNbr, ClientFileName);
        
        _PrintClient(Client);
        cout << "Update Client Info\n";
        cout << "========================\n";
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            _ReadClientInfo(Client);
            Client.Save(ClientFileName);


        }else{
            cout <<"The Update Operation Is Canceled";
        }


    }
};