#pragma once
#include <iostream>
#include "clsClientScreen.h"
#include "../../../MyLibrary/MyLib.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"
#include "clsShowClientsList.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
// #include "clsBankClient.h" becuase its include in clsClientScreen.h

class clsDepositScreen : protected clsClientScreen
{
private:
public:
    static void ShowDepositScreen(string ClientFileName)
    {
        system("clear");
        _DrawScreenHeader("Deposit Screen");
        string AccountNbr = _ReadExistingAccountNumber(ClientFileName);
        clsBankClient Client = clsBankClient::Find(AccountNbr, ClientFileName);
        _PrintClient(Client);
        double Amount = 0;
        Amount = clsInputValidate::ReadPositiveDbleNumber("\nPlease Enter deposit amount? ");
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            Client.Deposit(Amount, ClientFileName);
            cout << "\nAmount Deposited Successfully.\n";
            cout << "\nNew Balance Is: " << Client.GetAccountBalance();
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};