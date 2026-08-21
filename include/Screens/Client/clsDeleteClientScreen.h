#pragma once
#include <iostream>
#include "../../CORE/clsBankClient.h"
#include <iomanip>
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "clsClientScreen.h"
class clsDeleteClientScreen : protected clsClientScreen{public:
    static void ShowDeleteClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::eDeleteClient))
        {
             return;
        }

        _DrawScreenHeader("\t Delete Screen");
        string AccNbr = _ReadExistingAccountNumber();

        clsBankClient CurrentClient = clsBankClient::Find(AccNbr);
        _PrintClient(CurrentClient);
        cout << "Delete Client \n";
        cout << "========================\n";

        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentClient.Delete())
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
