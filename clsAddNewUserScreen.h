#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip> 
#include <cctype>
#include "clsUserScreen.h"
class clsAddNewUserScreen : protected clsUserScreen
{

public:
    static void ShowAddNewUserScreen(string UserFileName)
    {
        _DrawScreenHeader("Add New User Screen");
        string UserName = _ReadNewUserName(UserFileName);
        clsUser User = clsUser::GetNewUserObject(UserName);
        _ReadUserInfo(User);
        _SetUserPermissions(User);
        clsUser::enSaveResults SaveResult;
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            SaveResult = User.Save(UserFileName);
        }
        else
        {
            SaveResult = clsUser::enSaveResults::svCanceled;
        }
        _PrintResultOfOperation(SaveResult, User);
    }
};
