#pragma once
#include <iostream>

#include "../../CORE/clsScreen.h"
#include <iomanip>
#include "../../CORE/clsBankClient.h"

class clsShowTransfersLogScreen : protected clsScreen
{
private:

    

    static void _PrintTransferLogRecordLine(const clsBankClient::stTransferLogRecord& TransferLog)
    {

        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(21) << left << TransferLog.DateTime;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << TransferLog.FromAccountNumber;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << TransferLog.ToAccountNumber;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << TransferLog.Amount;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << TransferLog.FromAccountBalance;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << TransferLog.ToAccountBalance;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(10) << left << TransferLog.UserName;
    }   

public:
    static void ShowTransfersLogScreen()
    {


        vector<clsBankClient::stTransferLogRecord> vTransferData = clsBankClient::GetTransferLogRecord();

        string SubTitle = "\t    (" + to_string(vTransferData.size()) + ") Transfers Log(s).";
        string Title = "Transfers Log Screen";
        _DrawScreenHeader(Title, SubTitle);
        cout << clsUtil::YELLOW << "\n_______________________________________________________"
             << "_________________________________________\n"
             << clsUtil::RESET << endl;

        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(21) << "Date/Time";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "S.Account";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "D.Account";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "Amount";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "S.Balance";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "D.Balance";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "User Name";


        cout << clsUtil::YELLOW << "\n_______________________________________________________"
             << "_________________________________________\n"
             << clsUtil::RESET << endl;

        if (vTransferData.size() == 0)
        {
            cout << "\t\t\t\tNo Transfer Logs Available In the System!";
        }
        else
        {
            for (const clsBankClient::stTransferLogRecord& TransferLog : vTransferData)
            {
                _PrintTransferLogRecordLine(TransferLog);
                cout << endl;
            }
        }

        cout << clsUtil::YELLOW << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;
        cout << clsUtil::YELLOW << "\n_______________________________________________________";
        cout << "_________________________________________\n";
    }
};
