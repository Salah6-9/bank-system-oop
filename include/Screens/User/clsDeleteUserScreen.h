#pragma once

#include <iostream>
#include "../../CORE/clsScreen.h"
#include "../../CORE/clsUser.h"
#include <iomanip>
#include <cctype>
#include "../../Screens/User/clsUserScreen.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
class clsDeleteUserScreen : protected clsUserScreen{

public:
    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("Delete User Screen");
        string UserName = _ReadExistingUserName();
        clsUser CurrentUser = clsUser::Find(UserName);
        _PrintUser(CurrentUser);
        cout << "Delete User Info\n";
        cout << "========================\n";
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            if (CurrentUser.Delete())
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
