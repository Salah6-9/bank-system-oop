#pragma once
#include <iostream>
#include "../../Screens/Client/clsClientScreen.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../CORE/clsBankClient.h"
 class clsDepositScreen : protected clsClientScreen{
private:
public:
    static void ShowDepositScreen()
    {
        system("clear");
        _DrawScreenHeader("Deposit Screen");
        string AccountNbr = _ReadExistingAccountNumber();
        clsBankClient Client = clsBankClient::Find(AccountNbr );
        _PrintClient(Client);
        double Amount = 0;
        Amount = clsInputValidate::ReadPositiveDbleNumber("\nPlease Enter deposit amount? ");
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            Client.Deposit(Amount);
            cout << "\nAmount Deposited Successfully.\n";
            cout << "\nNew Balance Is: " << Client.GetAccountBalance();
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};
