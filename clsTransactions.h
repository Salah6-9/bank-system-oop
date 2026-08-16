#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../../../MyLibrary/MyLib.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"
#include "clsShowClientsList.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsDepositScreen.h"    
#include "clsWithdrawScreen.h"    
#include "clsTotalBalancesScreen.h"


class clsTransactions : protected clsScreen
{
private:
    enum enTransactionOptions
    {
        Deposit = 1,
        Withdraw,
        TotalBalances,
        BackToMainMenu
    };

    static enTransactionOptions _GetTransactionChoice()
    {
        int choice = MyLib::Read_num_in_range("Enter your choice (1-4): ", 1, 4);
        return static_cast<enTransactionOptions>(choice);
    }

    static void _RunTheChoiceOfTransaction(enTransactionOptions choise, string ClientFileName)
    {
        system("clear");
        switch (choise)
        {
        case enTransactionOptions::Deposit:
        {
            _ShowDepositScreen(ClientFileName);
            _GoBackToTransactionMenu(ClientFileName);
        }
        break;

        case enTransactionOptions::Withdraw:
        {

            _ShowWithdrawScreen(ClientFileName);
            _GoBackToTransactionMenu(ClientFileName);
        }
        break;

        case enTransactionOptions::TotalBalances:
        {

            _ShowTotalBalance(ClientFileName);
            _GoBackToTransactionMenu(ClientFileName);
        }
        break;

        case enTransactionOptions::BackToMainMenu:
        {
            return;
        }

        default:
            break;
        }
    }
    static void _GoBackToTransactionMenu(string ClientFileName)
    {
        MyLib::PauseAndClearScreen();
        ShowTransactionsMenuScreen(ClientFileName);
    }

    static void _ShowDepositScreen(string ClientFileName)
    {
        clsDepositScreen::ShowDepositScreen(ClientFileName);
    }
    static void _ShowWithdrawScreen(string ClientFileName)
    {
        clsWithdrawScreen::ShowWithdrawScreen(ClientFileName);
    }
    static void _ShowTotalBalance(string ClientFileName)
    {
        clsTotalBalancesScreen::ShowTotalBalance(ClientFileName);
    }

public:
    static void ShowTransactionsMenuScreen(string ClientFileName)
    {
        system("clear");
        if (!CheckAccessRights(clsUser::enPermissions::eTransaction))
        {
             return;// this will exit the function and it will not continue
        }

        _DrawScreenHeader("Transactions Screen");

        cout << setw(37) << left << ""
             << clsUtil::YELLOW << "===========================================\n"
             << clsUtil::RESET;

        cout << setw(37) << left << ""
             << clsUtil::CYAN << "             Transactions Menu             \n"
             << clsUtil::RESET;

        cout << setw(37) << left << ""
             << clsUtil::YELLOW << "===========================================\n"
             << clsUtil::RESET;

        cout << setw(37) << left << ""
             << clsUtil::GREEN << "\t[1] " << clsUtil::RESET
             << "Deposit.\n";

        cout << setw(37) << left << ""
             << clsUtil::RED << "\t[2] " << clsUtil::RESET
             << "Withdraw.\n";

        cout << setw(37) << left << ""
             << clsUtil::MAGENTA << "\t[3] " << clsUtil::RESET
             << "Total Balances.\n";

        cout << setw(37) << left << ""
             << clsUtil::BLUE << "\t[4] " << clsUtil::RESET
             << "Back to Main Menu.\n";

        cout << setw(37) << left << ""
             << clsUtil::YELLOW << "===========================================\n"
             << clsUtil::RESET;

        _RunTheChoiceOfTransaction(
            _GetTransactionChoice(),
            ClientFileName);
    }
};