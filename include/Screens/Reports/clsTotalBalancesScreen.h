#pragma once
#include <iostream>
#include "../../Screens/Client/clsClientScreen.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
#include "../../CORE/clsBankClient.h"
#include <vector>
#include <iomanip>

class clsTotalBalancesScreen : protected clsClientScreen
{

public:
    static void ShowTotalBalance()
{
    vector<clsBankClient> vClients = clsBankClient::GetClientsList();
    int size = vClients.size();
    
    string Title = "\t  Balances List Screen";
    string SubTitle = "\t    (" + to_string(size) + ") Client(s).";
    _DrawScreenHeader(Title, SubTitle);

    double TotalBalances = 0;

    cout << clsUtil::YELLOW 
         << "________________________________________________________________________________________________\n"
         << "________________________________________________________________________________________________\n"
         << clsUtil::RESET;

    cout << clsUtil::RED << "| " << clsUtil::RESET
         << left << setw(26) << "Account Number"
         << clsUtil::RED << "| " << clsUtil::RESET
         << left << setw(40) << "Client Name"
         << clsUtil::RED << "| " << clsUtil::RESET
         << left << setw(22) << "Balance"
         << clsUtil::RED << " |" << clsUtil::RESET
         << endl;

    cout << clsUtil::YELLOW
         << "|___________________________|_________________________________________|________________________|\n"
         << "|___________________________|_________________________________________|________________________|\n"
         << clsUtil::RESET;

    if (size == 0)
    {
        cout << "\t\t\tNo Clients Available In the System!\n";
    }
    else
    {
        for (const clsBankClient& Client : vClients)
        {
            cout << "| " 
                 << left << setw(26) << Client.GetAccountNumber()
                 << "| "
                 << left << setw(40) << Client.GetFullName()
                 << "| "
                 << right << setw(22) << fixed << setprecision(2) << Client.GetAccountBalance()
                 << " |" << endl;

            TotalBalances += Client.GetAccountBalance();
        }
    }

    cout << clsUtil::YELLOW
         << "|___________________________|_________________________________________|________________________|\n"
         << "|___________________________|_________________________________________|________________________|\n"
         << clsUtil::RESET;

    cout << clsUtil::GREEN
         << "\nTotal Balances = " 
         << clsUtil::MAGENTA 
         << fixed << setprecision(2) << TotalBalances
         << clsUtil::GREEN
         << "  (" << clsUtil::NumberToText(TotalBalances) << ")"
         << clsUtil::RESET
         << endl;

    cout << clsUtil::YELLOW
         << "_________________________________________________________________________________________________\n"
         << clsUtil::RESET;
}
};
