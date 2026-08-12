#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../../../MyLibrary/MyLib.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"

class clsMainScreen : protected clsScreen
{
private:
    enum enMenuOptions
    {
        AddClient = 1,
        ShowClientsList,
        FindClient,
        UpdateClientInfo,
        RemoveClient,
        TransactionOptions,
        ManageUsers,
        Logout
    };
    static short _GetMenuChoice()
    {
        // static_cast<enMenuOptions>
        short choice = clsInputValidate::Read_num_in_range(1, 8, "Enter your choice (1-8): ");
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
        case enMenuOptions::Logout:
            _LoginScreen();
            break;
        }
    }

    static void _AddNewClientScreen()
    {
        system("clear");

        cout << "Add New Client Screen";
    }
    static void _ShowClientListScreen()
    {
        system("clear");

        cout << "Show Client List Screen";
    }

    static void _FindClientScreen()
    {
        system("clear");

        cout << "_FindClientScreen";
    }
    static void _UpdateClientinfoScreen()
    {
        system("clear");
        cout << "_UpdateClientinfoScreen";
    }

    static void _RemoveClientScreen()
    {
        system("clear");
        cout << "_RemoveClientScreen";
    }
    static void _TransactionScreen()
    {
        system("clear");
        cout << "_TransactionScreen";
    }
    static void _MangeUsersScreen()
    {
        system("clear");
        cout << "_MangeUsersScreen";
    }
    static void _LoginScreen()
    {
        system("clear");
        cout << "_LoginScreen";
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
        cout << setw(37) << left << "" << clsUtil::RED << "\t[8] " << clsUtil::RESET << "Logout.\n";
        cout << setw(37) << left << "" << clsUtil::YELLOW << "===========================================\n"
             << clsUtil::RESET;

        _RunTheChoice(static_cast<enMenuOptions>(_GetMenuChoice()));
    }
};
