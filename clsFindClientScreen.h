#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsClientScreen.h"
#include <iomanip>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsFindClientScreen : protected clsClientScreen
{

private:


public:
    static void ShowFindClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::eFindClient))
        {
             return;
        }

        _DrawScreenHeader("Find Client Screen");
        string AccNbr = _ReadExistingAccountNumber();
        
        clsBankClient Client = clsBankClient::Find(AccNbr);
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