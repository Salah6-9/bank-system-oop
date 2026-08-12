#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include <iomanip>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsAddNewClientScreen : protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient &object)
    {
        object.SetFirstName(clsInputValidate::ReadString("Please Enter the New First Name: "));
        object.SetLastName(clsInputValidate::ReadString("Please Enter the New Last Name: "));
        object.SetPhone(clsInputValidate::ReadString("Please Enter the New Phone : "));
        object.SetEmail(clsInputValidate::ReadString("Please Enter the New Email : "));
        object.SetPinCode(clsInputValidate::ReadString("Please Enter the New Pin Code: "));
        object.SetAccountBalance(clsInputValidate::ReadPositiveDbleNumber("Please Enter the New Balance: "));
    }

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

    static void _PrintResultOfAdd(clsBankClient::enSaveResults SaveResult, const clsBankClient& NewClient)
    {
        switch (SaveResult)
        {
        case clsBankClient::enSaveResults::svSucceeded:
        {
            cout << "\nAccount Added Successfully :-)\n";
            _PrintClient(NewClient);
            break;
        }
        case clsBankClient::enSaveResults::svFaildEmbtyObject:
        {
            cout << "\nError account was not saved because it's Empty";
            break;
        }
        case clsBankClient::enSaveResults::svFaildAccountNumberExists:
        {
            cout << "\nError account was not saved because account number is used!\n";
            break;
        }
        case clsBankClient::enSaveResults::svCanceled:
        {
            cout << "\n The Operation is Canceled\n";
            break;
        }
        }
    }

public:
    static clsBankClient AddNewClient(string ClientFileName)
    {
        string AccNbr;
        bool ClientExist;
        do
        {
            AccNbr = clsInputValidate::ReadString("\nEnter The Account Number? ");
            ClientExist = clsBankClient::IsClientExist(AccNbr, ClientFileName);
            if (ClientExist)
                cout << "\nAccount Number Is Already Used, Choose another one: ";
        } while (ClientExist);

        cout << "Add Client \n";
        cout << "========================\n";

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccNbr);

        _ReadClientInfo(NewClient);
        clsBankClient::enSaveResults SaveResult;
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            SaveResult = NewClient.Save(ClientFileName);
        }
        else
        {
            SaveResult = clsBankClient::enSaveResults::svCanceled;
        }
        _PrintResultOfAdd(SaveResult, NewClient);

        return NewClient;
    }

    static void ShowAddNewClientScreen(string ClientFileName)
    {
        _DrawScreenHeader("\t Add New Client Screen");
        AddNewClient(ClientFileName);
    }
};