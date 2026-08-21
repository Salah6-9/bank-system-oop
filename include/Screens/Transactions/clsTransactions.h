#pragma once
#include <iostream>
#include "../../CORE/clsScreen.h"
#include "../../Utilities/MyLibrary/MyLib.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
#include "../../Screens/Client/clsShowClientsList.h"
#include "../../Screens/Client/clsAddNewClientScreen.h"
#include "../../Screens/Client/clsDeleteClientScreen.h"
#include "../../Screens/Client/clsUpdateClientScreen.h"
#include "../../Screens/Client/clsFindClientScreen.h"
#include "../../Screens/Transactions/clsDepositScreen.h"
#include "../../Screens/Transactions/clsWithdrawScreen.h"
#include "../../Screens/Reports/clsTotalBalancesScreen.h"
#include "../../Screens/Transactions/clsTransferScreen.h"
#include "../../Screens/Reports/clsShowTransfersLogScreen.h"
class clsTransactions : protected clsScreen
{
private:
    enum enTransactionOptions
    {
        Deposit = 1,
        Withdraw,
        TotalBalances,
        Transfer,
        TransfersLog,
        BackToMainMenu
    };

    static enTransactionOptions _GetTransactionChoice()
    {
        int choice = MyLib::Read_num_in_range("Enter your choice (1-6): ", 1, 6);
        return static_cast<enTransactionOptions>(choice);
    }

    static void _RunTheChoiceOfTransaction(enTransactionOptions choise)
    {
        system("clear");
        switch (choise)
        {
        case enTransactionOptions::Deposit:
        {
            _ShowDepositScreen();
            _GoBackToTransactionMenu();
        }
        break;

        case enTransactionOptions::Withdraw:
        {

            _ShowWithdrawScreen();
            _GoBackToTransactionMenu();
        }
        break;

        case enTransactionOptions::TotalBalances:
        {

            _ShowTotalBalance();
            _GoBackToTransactionMenu();
        }
        break;
        
        case enTransactionOptions::Transfer:
        {
            _ShowTransferScreen();
            _GoBackToTransactionMenu();
        }
        break;

        case enTransactionOptions::TransfersLog:
        {
            _ShowTransfersLogScreen();
            _GoBackToTransactionMenu();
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
    static void _GoBackToTransactionMenu()
    {
        MyLib::PauseAndClearScreen();
        ShowTransactionsMenuScreen();
    }

    static void _ShowDepositScreen()
    {
        clsDepositScreen::ShowDepositScreen();
    }
    static void _ShowWithdrawScreen()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
    }
    static void _ShowTotalBalance()
    {
        clsTotalBalancesScreen::ShowTotalBalance();
    }

    static void _ShowTransferScreen()
    {
        clsTransferScreen::ShowTransferScreen();
    }
    static void _ShowTransfersLogScreen()
    {
        clsShowTransfersLogScreen::ShowTransfersLogScreen();
    }
public:
    static void ShowTransactionsMenuScreen()
    {
        system("clear");
        if (!CheckAccessRights(clsUser::enPermissions::eTransaction))
        {
            return; // this will exit the function and it will not continue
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
             << "Transfer.\n";

        cout << setw(37) << left << ""
             << clsUtil::BLUE << "\t[5] " << clsUtil::RESET
             << "Transfers Log.\n";

        cout << setw(37) << left << ""
             << clsUtil::BLUE << "\t[6] " << clsUtil::RESET
             << "Back to Main Menu.\n";

        cout << setw(37) << left << ""
             << clsUtil::YELLOW << "===========================================\n"
             << clsUtil::RESET;

        _RunTheChoiceOfTransaction(
            _GetTransactionChoice());
    }
};
