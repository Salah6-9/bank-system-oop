#pragma once
#include <iostream>
#include "../../Screens/Client/clsClientScreen.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../CORE/clsBankClient.h"
 class clsWithdrawScreen : protected clsClientScreen{
private:
public:
    static void ShowWithdrawScreen()
    {
        system("clear");
        _DrawScreenHeader("Withdraw Screen");
        string AccountNbr = _ReadExistingAccountNumber();
        clsBankClient Client = clsBankClient::Find(AccountNbr);
        _PrintClient(Client);
        double Amount = 0;
        Amount = clsInputValidate::ReadPositiveDbleNumber("\nPlease Enter Withdraw amount? ");
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (Client.Withdraw(Amount))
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
