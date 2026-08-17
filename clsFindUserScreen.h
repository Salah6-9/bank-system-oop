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
    static void ShowFindUserScreen()
    {
        _DrawScreenHeader("Find User Screen");

        string UserName = _ReadExistingUserName();

        clsUser User = clsUser::Find(UserName);

        cout << "\nUser Found :-)\n";
        _PrintUser(User);
    }
};