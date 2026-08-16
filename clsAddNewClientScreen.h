#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsClientScreen.h"
#include <iomanip>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsAddNewClientScreen : protected clsClientScreen
{
private:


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
        string AccNbr = _ReadNewAccountNumber(ClientFileName);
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
        if (!CheckAccessRights(clsUser::enPermissions::eAddNewClient))
        {
             return;
        }

        _DrawScreenHeader("Add New Client Screen");
        AddNewClient(ClientFileName);
    }
};