#pragma once

#include <iostream>
#include "../../CORE/clsScreen.h"
#include "../../CORE/clsUser.h"
#include <iomanip>
#include <cctype>
#include "../../Screens/User/clsUserScreen.h"
#include "../../Screens/Client/clsClientScreen.h"

#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
using namespace std;class clsTransferScreen : protected clsClientScreen{private:
    static double _ReadAmount(const clsBankClient &ClientFrom)
    {
        double Amount = clsInputValidate::ReadPositiveDbleNumber(
            "\nEnter Transfer Amount? ");

        while (Amount > ClientFrom.GetAccountBalance())
        {
            cout << "\nAmount Exceeds the available balance.";
            Amount = clsInputValidate::ReadPositiveDbleNumber(
                "\nEnter another Amount? ");
        }

        return Amount;
    }

    static string _ReadAccountNumberTo(
        const string &AccountNumberFrom)
    {
        string AccountNumber;

        do
        {
            AccountNumber = _ReadExistingAccountNumber(
                "\nPlease Enter Account Number To Transfer To? ");

            if (AccountNumber == AccountNumberFrom)
            {
                cout << "\nYou cannot transfer money to the same account.\n";
            }

        } while (AccountNumber == AccountNumberFrom);

        return AccountNumber;
    }

public:
    static void ShowTransferScreen()
    {
        _DrawScreenHeader("Transfer  Screen");
        string AccountNumberFrom = _ReadExistingAccountNumber("\nPlease Enter Account Number To Transfer From? ");
        clsBankClient ClientFrom = clsBankClient::Find(AccountNumberFrom);
        _PrintClientShortCard(ClientFrom);

        string AccountNumberTo = _ReadAccountNumberTo(AccountNumberFrom);

        clsBankClient ClientTo = clsBankClient::Find(AccountNumberTo);
        _PrintClientShortCard(ClientTo);
        double Amount = _ReadAmount(ClientFrom);
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {

            if (ClientFrom.Transfer(ClientTo, Amount))
            {
                cout << "\ntransfer done successfully";
                _PrintClientShortCard(ClientFrom);
                _PrintClientShortCard(ClientTo);
            }
            else
            {
                cout << "\nTransfer Failed";
            }
        }
        else
        {
            cout << "\nTransfer Canceled";
        }
    }
};
