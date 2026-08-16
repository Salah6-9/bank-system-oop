#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsListUsersScreen.h"
#include "../../../MyLibrary/MyLib.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
class clsManageUsersScreen : protected clsScreen
{
private:
    enum enManageUsersOption
    {
        enListUsers = 1,
        enAddNewUser,
        enDeleteUsers,
        enUpdateUsers,
        enFindUsers,
        enBackToMainMenu,
    };
    static short _GetManageUsersOption()
    {
        int choice = MyLib::Read_num_in_range("Enter your choice (1-6): ", 1, 6);
        return choice;
    }
    
    static void _RunManageUsersChoice(enManageUsersOption choise,string UserFileName)
    {
        system("clear");
        switch (choise)
        {
        case enManageUsersOption::enListUsers:
        {
            _ShowUsersDetails(UserFileName);
            _GoBackToManageUsersMenu(UserFileName);
            break;
        }

        case enManageUsersOption::enAddNewUser:
        {

            _ShowAddNewUsersScreen(UserFileName);
            _GoBackToManageUsersMenu(UserFileName);
            break;
        }

        case enManageUsersOption::enDeleteUsers:
        {

            _ShowDeleteUserScreen(UserFileName);
            _GoBackToManageUsersMenu(UserFileName);
            break;
        }

        case enManageUsersOption::enUpdateUsers:
        {
            _ShowUpdateUserScreen(UserFileName);
            _GoBackToManageUsersMenu(UserFileName);
            break;
        }

        case enManageUsersOption::enFindUsers:
        {

            _ShowFindUserScreen(UserFileName);
            _GoBackToManageUsersMenu(UserFileName);
            break;
        }

        case enManageUsersOption::enBackToMainMenu:
        {
            return;
        }
        }
    }

    static void _GoBackToManageUsersMenu(string UserFileName)
    {
        MyLib::PauseAndClearScreen();
        ShowManageUsersMenuScreen(UserFileName);
    }
    
    static void _ShowUsersDetails(string UserFileName)
    {
        system("clear");
        clsListUsersScreen::ShowUsersList(UserFileName);
    }

    static void _ShowAddNewUsersScreen(string UserFileName)
    {
        system("clear");
        clsAddNewUserScreen::ShowAddNewUserScreen(UserFileName);
        
    }

    static void _ShowDeleteUserScreen(string UserFileName)
    {
        system("clear");
        clsDeleteUserScreen::ShowDeleteUserScreen(UserFileName);
    }

    static void _ShowUpdateUserScreen(string UserFileName)
    {
        system("clear");
        clsUpdateUserScreen::ShowUpdateUserScreen(UserFileName);
    }

    static void _ShowFindUserScreen(string UserFileName)
    {
        system("clear");
        clsFindUserScreen::ShowFindUserScreen(UserFileName);
    }

public:
static void ShowManageUsersMenuScreen(string UsersFileName)
{
    system("clear");
            if (!CheckAccessRights(clsUser::enPermissions::eManageUsers))
        {
             return;// this will exit the function and it will not continue
        }

    _DrawScreenHeader("Manage Users Screen");

    cout << setw(37) << left << ""
         << clsUtil::YELLOW << "===========================================\n"
         << clsUtil::RESET;

    cout << setw(37) << left << ""
         << clsUtil::CYAN << "            Manage Users Menu             \n"
         << clsUtil::RESET;

    cout << setw(37) << left << ""
         << clsUtil::YELLOW << "===========================================\n"
         << clsUtil::RESET;

    cout << setw(37) << left << ""
         << clsUtil::GREEN << "\t[1] " << clsUtil::RESET
         << "List Users.\n";

    cout << setw(37) << left << ""
         << clsUtil::GREEN << "\t[2] " << clsUtil::RESET
         << "Add New User.\n";

    cout << setw(37) << left << ""
         << clsUtil::RED << "\t[3] " << clsUtil::RESET
         << "Delete Users.\n";

    cout << setw(37) << left << ""
         << clsUtil::MAGENTA << "\t[4] " << clsUtil::RESET
         << "Update Users.\n";

    cout << setw(37) << left << ""
         << clsUtil::CYAN << "\t[5] " << clsUtil::RESET
         << "Find Users.\n";

    cout << setw(37) << left << ""
         << clsUtil::BLUE << "\t[6] " << clsUtil::RESET
         << "Back to Main Menu.\n";

    cout << setw(37) << left << ""
         << clsUtil::YELLOW << "===========================================\n"
         << clsUtil::RESET;

    _RunManageUsersChoice(
        static_cast<enManageUsersOption>(_GetManageUsersOption()),UsersFileName);

}
};
