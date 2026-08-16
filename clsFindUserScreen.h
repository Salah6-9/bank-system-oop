#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include <cctype>
#include "clsUserScreen.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsFindUserScreen : protected clsUserScreen

{

public:
    static void ShowFindUserScreen(string UserFileName)
    {
        _DrawScreenHeader("Find User Screen");

        string UserName = _ReadExistingUserName(UserFileName);

        clsUser User = clsUser::Find(UserName, UserFileName);

        cout << "\nUser Found :-)\n";
        _PrintUser(User);
    }
};