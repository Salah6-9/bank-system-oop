#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsClientScreen.h"
#include <iomanip>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsUpdateClientScreen : protected clsClientScreen
{
public:
    static void ShowUpdateClientScreen(string ClientFileName)
    {
        if (!CheckAccessRights(clsUser::enPermissions::eUpdateClient))
        {
             return;
        }

        _DrawScreenHeader("Update Client Screen");
        string AccNbr=_ReadExistingAccountNumber(ClientFileName);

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