#pragma once
#include <iostream>
#include "../../CORE/clsBankClient.h"
#include "../../CORE/clsScreen.h"
#include <iomanip>


class clsShowClientsList : protected clsScreen
{
private:
    static void _PrintClientRecordLine(const clsBankClient &Client)
    {
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << Client.GetFullName();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << Client.GetAccountNumber();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << Client.GetPhone();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(35) << left << Client.GetEmail();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << Client.GetPinCode();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(12) << left << Client.GetAccountBalance();
    }
    
public:
    static void ShowClientsList()
    {
       
        if (!CheckAccessRights(clsUser::enPermissions::eClientListe))
        {
             return;// this will exit the function and it will not continue
        }
        vector<clsBankClient> vClients = clsBankClient::GetClientsList();

        string SubTitle = "(" + to_string(vClients.size()) + ") Client(s).";
        string Title = "Client List Screen";
        _DrawScreenHeader(Title, SubTitle);
        cout << clsUtil::YELLOW << "\n_______________________________________________________"
             << "____________________________________________________________\n"
             << clsUtil::RESET << endl;

        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(15) << "Account Number";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(20) << "Client Name";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(12) << "Phone";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(35) << "Email";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "Pin Code";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(12) << "Balance";

        cout << clsUtil::YELLOW  << "\n_______________________________________________________"
             << "____________________________________________________________\n"
             << clsUtil::RESET << endl;

        if (vClients.size() == 0)
        {
            cout << "\t\t\t\tNo Clients Available In the System!";
        }
        else
        {
            for (const clsBankClient &Client : vClients)
            {
                _PrintClientRecordLine(Client);
                cout << endl;
            }
        }

        cout << clsUtil::YELLOW << "\n_______________________________________________________"
             << "____________________________________________________________\n"
             << endl;
        cout << clsUtil::YELLOW << "\n_______________________________________________________"
             << "____________________________________________________________\n";
        double TotalBalances = clsBankClient::GetTotalBalances();
        cout << "\t\t\t\t Total Balances =" << TotalBalances << endl;
        cout << "\t\t\t\t  (" << clsUtil::NumberToText(TotalBalances) << ") " << endl;
    }
};
