#pragma once
#include <iostream>
#include "../../CORE/clsBankClient.h"
#include "../../Screens/Client/clsClientScreen.h"
#include <iomanip>
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
class clsUpdateClientScreen : protected clsClientScreen{public:
    static void ShowUpdateClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::eUpdateClient))
        {
             return;
        }

        _DrawScreenHeader("Update Client Screen");
        string AccNbr=_ReadExistingAccountNumber();

        clsBankClient Client = clsBankClient::Find(AccNbr);
        
        _PrintClient(Client);
        cout << "Update Client Info\n";
        cout << "========================\n";
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            _ReadClientInfo(Client);
            Client.Save();


        }else{
            cout <<"The Update Operation Is Canceled";
        }


    }
};
