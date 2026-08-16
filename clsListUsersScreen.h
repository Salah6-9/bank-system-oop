#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include <vector>
#include <string>
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"   

class clsListUsersScreen : protected clsScreen
{

private:
    static void _PrintUserRecordLine(const clsUser &User)
    {

        cout << clsUtil::RED <<"| " << clsUtil::RESET << left << setw(15) << User.GetUserName();
        cout << clsUtil::RED <<"| " << clsUtil::RESET << left << setw(20) << User.GetFullName();
        cout << clsUtil::RED <<"| " << clsUtil::RESET << left << setw(12) << User.GetPhone();
        cout << clsUtil::RED <<"| " << clsUtil::RESET << left << setw(20) << User.GetEmail();
        cout << clsUtil::RED <<"| " << clsUtil::RESET << left << setw(10) << User.GetPassword();
        cout << clsUtil::RED <<"| " << clsUtil::RESET << left << setw(12) << User.GetPermission();
    }

public:
 static void ShowUsersList(string UsersFileName)
    {
        vector<clsUser> vUsers = clsUser::GetUsersList(UsersFileName);

        string SubTitle = "\t    (" + to_string(vUsers.size()) + ") User(s).";
        string Title = "User List Screen";
        _DrawScreenHeader(Title, SubTitle);
        cout << clsUtil::YELLOW << "\n_______________________________________________________"
             << "___________________________________________\n"
             << clsUtil::RESET << endl;

        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(15) << "User Name";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(20) << "Full Name";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(12) << "Phone";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(20) << "Email";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(10) << "Password";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(12) << "Permission";

        cout << clsUtil::YELLOW << "\n_________________________________________________________"
             << "_________________________________________\n"
             << clsUtil::RESET << endl;

        if (vUsers.empty())
        {
            cout << "\t\t\t\tNo Users Available In the System!";
        }
        else
        {
            for (const clsUser &User : vUsers)
            {
                _PrintUserRecordLine(User);
                cout << endl;
            }
        }

        cout << clsUtil::YELLOW << "\n_________________________________________________________";
        cout << "_________________________________________\n"
             << endl;
    }
};