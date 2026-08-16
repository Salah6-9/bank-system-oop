#pragma once
#include <iostream>
#include "clsBankClient.h"
#include <iomanip>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "clsClientScreen.h"
class clsDeleteClientScreen : protected clsClientScreen
{
public:
    static void ShowDeleteClientScreen(string ClientFileName)
    {
        if (!CheckAccessRights(clsUser::enPermissions::eDeleteClient))
        {
             return;
        }

        _DrawScreenHeader("\t Delete Screen");
        string AccNbr = _ReadExistingAccountNumber(ClientFileName);

        clsBankClient CurrentClient = clsBankClient::Find(AccNbr, ClientFileName);
        _PrintClient(CurrentClient);
        cout << "Delete Client \n";
        cout << "========================\n";

        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentClient.Delete(ClientFileName))
            {

                cout << "The Client Deleted Successfully :-) ";
            }
            else
            {

                cout << "\nThe Delete Operation Failed!\n";
            }
        }
        else
        {
            cout << "\nThe Delete Operation Was Canceled.\n";
        }
    }
};