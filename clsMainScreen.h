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
#include "clsTransactions.h"
#include "clsManageUsersScreen.h"
#include "Global.h"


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
        Logout
    };
    static short _GetMenuChoice()
    {
        // static_cast<enMenuOptions>
        short choice = clsInputValidate::Read_num_in_range(1, 8, "Enter your choice (1-8): ");
        return (choice);
    }
    static void _GoToMainMenue(string ClientFileName,string UsreFileName)
    {

        MyLib::PauseAndClearScreen();
        ShowMainMenue(ClientFileName,UsreFileName);
    }
    static void _RunTheChoice(enMenuOptions choise,string ClientFileName,string UserFileName)
    {
        system("clear");
        switch (choise)
        {
        case enMenuOptions::ShowClientsList:
        {
            _ShowClientListScreen(ClientFileName);
            _GoToMainMenue(ClientFileName,UserFileName);
            break;
        }

        case enMenuOptions::AddClient:
        {
            _AddNewClientScreen(ClientFileName);
            _GoToMainMenue(ClientFileName,UserFileName);
            break;
        }

        case enMenuOptions::RemoveClient:
        {
            _RemoveClientScreen(ClientFileName);
            _GoToMainMenue(ClientFileName,UserFileName);
            break;
        }

        case enMenuOptions::UpdateClientInfo:
        {
            _UpdateClientinfoScreen(ClientFileName);
            _GoToMainMenue(ClientFileName,UserFileName);
            break;
        }

        case enMenuOptions::FindClient:
        {
            _FindClientScreen(ClientFileName);
            _GoToMainMenue(ClientFileName,UserFileName);
            break;
        }

        case enMenuOptions::TransactionOptions:
        {
            _TransactionScreen(ClientFileName);
            _GoToMainMenue(ClientFileName,UserFileName);
            break;
        }
        case enMenuOptions::ManageUsers:
        {
            _MangeUsersScreen(UserFileName);
            _GoToMainMenue(ClientFileName,UserFileName);
            break;
        }
        case enMenuOptions::Logout:
            _Logout();
            break;
        }
    }

    static void _AddNewClientScreen(string ClientFileName)
    {
        system("clear");

        clsAddNewClientScreen::ShowAddNewClientScreen(ClientFileName);
    }
    static void _ShowClientListScreen(string ClientFileName)
    {
        system("clear");

        clsShowClientsList::ShowClientsList(ClientFileName);
    }

    static void _FindClientScreen(string ClientFileName)
    {
        system("clear");

        clsFindClientScreen::ShowFindClientScreen(ClientFileName);
    }
    static void _UpdateClientinfoScreen(string ClientFileName)
    {
        system("clear");
        clsUpdateClientScreen::ShowUpdateClientScreen(ClientFileName);
    }

    static void _RemoveClientScreen(string ClientFileName)
    {
        system("clear");
        clsDeleteClientScreen::ShowDeleteClientScreen(ClientFileName);
    }
    static void _TransactionScreen(string ClientFileName)
    {
        system("clear");
        clsTransactions::ShowTransactionsMenuScreen(ClientFileName); // Updated to pass client file name
    }
    static void _MangeUsersScreen(string UsreFileName)
    {
        system("clear");
        clsManageUsersScreen::ShowManageUsersMenuScreen(UsreFileName);
    }
    static void _Logout()
    {
        system("clear");
        CurrentUser =clsUser::GetEmptyUserObject();

    }

public:
    static void ShowMainMenue(string ClientFileName,string UsreFileName)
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

        _RunTheChoice(static_cast<enMenuOptions>(_GetMenuChoice()),ClientFileName,UsreFileName);
    }
};
