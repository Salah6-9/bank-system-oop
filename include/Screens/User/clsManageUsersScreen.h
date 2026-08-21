#pragma once
#include <iostream>
#include <iomanip>
#include "../../CORE/clsScreen.h"
#include "../../Screens/User/clsListUsersScreen.h"
#include "../../Utilities/MyLibrary/MyLib.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
#include "../../Screens/User/clsAddNewUserScreen.h"
#include "../../Screens/User/clsDeleteUserScreen.h"
#include "../../Screens/User/clsUpdateUserScreen.h"
#include "../../Screens/User/clsFindUserScreen.h"
#include "../../CORE/Global.h"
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
    
    static void _RunManageUsersChoice(enManageUsersOption choise)
    {
        system("clear");
        switch (choise)
        {
        case enManageUsersOption::enListUsers:
        {
            _ShowUsersDetails();
            _GoBackToManageUsersMenu();
            break;
        }

        case enManageUsersOption::enAddNewUser:
        {

            _ShowAddNewUsersScreen();
            _GoBackToManageUsersMenu();
            break;
        }

        case enManageUsersOption::enDeleteUsers:
        {

            _ShowDeleteUserScreen();
            _GoBackToManageUsersMenu();
            break;
        }

        case enManageUsersOption::enUpdateUsers:
        {
            _ShowUpdateUserScreen();
            _GoBackToManageUsersMenu();
            break;
        }

        case enManageUsersOption::enFindUsers:
        {

            _ShowFindUserScreen();
            _GoBackToManageUsersMenu();
            break;
        }

        case enManageUsersOption::enBackToMainMenu:
        {
            return;
        }
        }
    }

    static void _GoBackToManageUsersMenu()
    {
        MyLib::PauseAndClearScreen();
        ShowManageUsersMenuScreen();
    }
    
    static void _ShowUsersDetails()
    {
        system("clear");
        clsListUsersScreen::ShowUsersList();
    }

    static void _ShowAddNewUsersScreen()
    {
        system("clear");
        clsAddNewUserScreen::ShowAddNewUserScreen();
        
    }

    static void _ShowDeleteUserScreen()
    {
        system("clear");
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }

    static void _ShowUpdateUserScreen()
    {
        system("clear");
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }

    static void _ShowFindUserScreen()
    {
        system("clear");
        clsFindUserScreen::ShowFindUserScreen();
    }

public:
static void ShowManageUsersMenuScreen()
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
        static_cast<enManageUsersOption>(_GetManageUsersOption()));

}
};
