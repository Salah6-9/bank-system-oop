#pragma once
#include <iostream>
#include "clsClientScreen.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "clsBankClient.h" 

class clsWithdrawScreen : protected clsClientScreen
{
private:
public:
    static void ShowWithdrawScreen(string ClientFileName)
    {
        system("clear");
        _DrawScreenHeader("Withdraw Screen");
        string AccountNbr = _ReadExistingAccountNumber(ClientFileName);
        clsBankClient Client = clsBankClient::Find(AccountNbr, ClientFileName);
        _PrintClient(Client);
        double Amount = 0;
        Amount = clsInputValidate::ReadPositiveDbleNumber("\nPlease Enter Withdraw amount? ");
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (Client.Withdraw(Amount, ClientFileName))
            {

                cout << "\nAmount Withdraw Successfully.\n";
                cout << "\nNew Balance Is: " << Client.GetAccountBalance();
            }
            else
            {
                cout << "\nCannot withdraw, Insuffecient Balance!\n";
                cout << "\nAmout to withdraw is: " << Amount;
                cout << "\nYour Balance is: " << Client.GetAccountBalance();
            }
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};