#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include <cctype>
#include "clsUserScreen.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsUpdateUserScreen : protected clsUserScreen

{

public:
    static void ShowUpdateUserScreen(string UserFileName)
    {
        _DrawScreenHeader("Update User Screen");
        string UserName =_ReadExistingUserName(UserFileName);

        clsUser User = clsUser::Find(UserName, UserFileName);
        
        _PrintUser(User);
        cout << "Update User Info\n";
        cout << "========================\n";
        clsUser::enSaveResults SaveResult;
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            _ReadUserInfo(User);
            _SetUserPermissions(User);
            SaveResult = User.Save(UserFileName);


        }else{
            SaveResult = clsUser::enSaveResults::svCanceled;
        }
        _PrintResultOfOperation(SaveResult, User);


    
    }


};