#pragma once

#include <iostream>
#include "../../CORE/clsScreen.h"
#include "../../CORE/clsUser.h"
#include <iomanip>
#include <cctype>
#include "../../Screens/User/clsUserScreen.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
class clsFindUserScreen : protected clsUserScreen{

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
