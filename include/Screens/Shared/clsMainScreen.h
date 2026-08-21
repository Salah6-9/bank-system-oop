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
#include "../../Screens/Transactions/clsTransactions.h"
#include "../../Screens/User/clsManageUsersScreen.h"
#include "../../Screens/Reports/clsShowLoginRegisterScreen.h"
#include "../../CORE/Global.h"
#include "../../Screens/Currencies/clsShowCurrencyMainScreen.h"

class clsMainScreen : protected clsScreen
{
private:
    enum enMenuOptions
    {
        ShowClientsList =1,
        AddClient ,
        RemoveClient,
        UpdateClientInfo,
        FindClient,
        TransactionOptions,
        ManageUsers,
        LoginRegister,
        CurrencyExchanges,
        Logout
    };
    static short _GetMenuChoice()
    {
        // static_cast<enMenuOptions>
        short choice = clsInputValidate::Read_num_in_range(1, 10, "Enter your choice (1-10): ");
        return (choice);
    }
    static void _GoToMainMenue()
    {

        MyLib::PauseAndClearScreen();
        ShowMainMenue();
    }
    static void _RunTheChoice(enMenuOptions choise)
    {
        system("clear");
        switch (choise)
        {
        case enMenuOptions::ShowClientsList:
        {
            _ShowClientListScreen();
            _GoToMainMenue();
            break;
        }

        case enMenuOptions::AddClient:
        {
            _AddNewClientScreen();
            _GoToMainMenue();
            break;
        }

        case enMenuOptions::RemoveClient:
        {
            _RemoveClientScreen();
            _GoToMainMenue();
            break;
        }

        case enMenuOptions::UpdateClientInfo:
        {
            _UpdateClientinfoScreen();
            _GoToMainMenue();
            break;
        }

        case enMenuOptions::FindClient:
        {
            _FindClientScreen();
            _GoToMainMenue();
            break;
        }

        case enMenuOptions::TransactionOptions:
        {
            _TransactionScreen();
            _GoToMainMenue();
            break;
        }
        case enMenuOptions::ManageUsers:
        {
            _MangeUsersScreen();
            _GoToMainMenue();
            break;
        }

        case enMenuOptions::LoginRegister:
        {
            _LoginRegisterScreen();
            _GoToMainMenue();
            break;
        }  
        
        case enMenuOptions::CurrencyExchanges:
        {
            _CurrencyExchangesScreen();
            _GoToMainMenue();
            break;
        }
        
        case enMenuOptions::Logout:
            _Logout();
            break;
        }
    }

    static void _AddNewClientScreen()
    {
        system("clear");

        clsAddNewClientScreen::ShowAddNewClientScreen();
    }
    static void _ShowClientListScreen()
    {
        system("clear");

        clsShowClientsList::ShowClientsList();
    }

    static void _FindClientScreen()
    {
        system("clear");

        clsFindClientScreen::ShowFindClientScreen();
    }
    static void _UpdateClientinfoScreen()
    {
        system("clear");
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }

    static void _RemoveClientScreen()
    {
        system("clear");
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }
    static void _TransactionScreen()
    {
        system("clear");
        clsTransactions::ShowTransactionsMenuScreen();
    }
    static void _MangeUsersScreen()
    {
        system("clear");
        clsManageUsersScreen::ShowManageUsersMenuScreen();
    }
    static void _LoginRegisterScreen()
    {
        system("clear");
        clsShowLoginRegisterScreen::ShowLoginRegisterScreen();
    }
    static void _CurrencyExchangesScreen()
    {
        system("clear");
        clsShowCurrencyMainScreen::ShowCurrencyMenuScreen();
    }
    static void _Logout()
    {
        system("clear");
        CurrentUser =clsUser::GetEmptyUserObject();

    }
public:
    static void ShowMainMenue()
    {
        system("clear");                    
        _DrawScreenHeader("Main Screen");


        cout << setw(37) << left << "" << clsUtil::YELLOW << "===========================================\n"
             << clsUtil::RESET;
        cout << setw(37) << left << "" << clsUtil::CYAN << "                 Main Menu                   \n"
             << clsUtil::RESET;
        cout << setw(37) << left << "" << clsUtil::YELLOW << "===========================================\n"
             << clsUtil::RESET;
        cout << setw(37) << left << "" << clsUtil::BLUE << "\t[1] " << clsUtil::RESET << "Show Client List.\n";
        cout << setw(37) << left << "" << clsUtil::BLUE << "\t[2] " << clsUtil::RESET << "Add New Client.\n";
        cout << setw(37) << left << "" << clsUtil::RED << "\t[3] " << clsUtil::RESET << "Delete Client.\n";
        cout << setw(37) << left << "" << clsUtil::BLUE << "\t[4] " << clsUtil::RESET << "Update Client Info.\n";
        cout << setw(37) << left << "" << clsUtil::BLUE << "\t[5] " << clsUtil::RESET << "Find Client.\n";
        cout << setw(37) << left << "" << clsUtil::MAGENTA << "\t[6] " << clsUtil::RESET << "Transactions.\n";
        cout << setw(37) << left << "" << clsUtil::MAGENTA << "\t[7] " << clsUtil::RESET << "Manage Users.\n";
        cout << setw(37) << left << "" << clsUtil::GREEN << "\t[8] " << clsUtil::RESET << "Login Register.\n";
        cout << setw(37) << left << "" << clsUtil::GREEN << "\t[9] " << clsUtil::RESET << "Currency Exchanges.\n";
        cout << setw(37) << left << "" << clsUtil::RED << "\t[10] " << clsUtil::RESET << "Logout.\n";
        cout << setw(37) << left << "" << clsUtil::YELLOW << "===========================================\n"
             << clsUtil::RESET;

        _RunTheChoice(static_cast<enMenuOptions>(_GetMenuChoice()));
    }
};
