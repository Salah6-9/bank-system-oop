#pragma once

#include <iostream>
#include "../../CORE/clsScreen.h"
#include "../../CORE/clsUser.h"
#include <iomanip>
#include <cctype>
#include "../../Screens/User/clsUserScreen.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
class clsUpdateUserScreen : protected clsUserScreen{

public:
    static void ShowUpdateUserScreen()
    {
        _DrawScreenHeader("Update User Screen");
        string UserName =_ReadExistingUserName();

        clsUser User = clsUser::Find(UserName);
        
        _PrintUser(User);
        cout << "Update User Info\n";
        cout << "========================\n";
        clsUser::enSaveResults SaveResult;
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            _ReadUserInfo(User);
            _SetUserPermissions(User);
            SaveResult = User.Save();


        }else{
            SaveResult = clsUser::enSaveResults::svCanceled;
        }
        _PrintResultOfOperation(SaveResult, User);


    
    }


};
