#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include <cctype>
#include "clsUserScreen.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsDeleteUserScreen : protected clsUserScreen

{

public:
    static void ShowDeleteUserScreen(string UserFileName)
    {
        _DrawScreenHeader("Delete User Screen");
        string UserName = _ReadExistingUserName(UserFileName);
        clsUser CurrentUser = clsUser::Find(UserName, UserFileName);
        _PrintUser(CurrentUser);
        cout << "Delete User Info\n";
        cout << "========================\n";
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentUser.Delete(UserFileName))
            {

                cout << "The User Deleted Successfully :-) ";
            }
            else
            {

                cout << "\nThe Delete Operation Failed!\n";
            }
        }
        else
        {
            cout << "\nThe Delete Operation Was Canceled.\n";
        }
    }
};