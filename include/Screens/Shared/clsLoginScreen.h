#pragma once
#include "../../CORE/clsScreen.h"
#include "../../CORE/clsUser.h"
#include <iostream>
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
// #include "../../Utilities/MyLibrary/modules/MyFile.h"
#include "../../Screens/Shared/clsMainScreen.h"
#include "../../CORE/Global.h"
#include <iomanip>

class clsLoginScreen : protected clsScreen
{
private:
   
    static bool _Login()
    {
        bool LoginFailed = false;
        string UserName, PassWord;
        short FaildLoginCount = 0;
        do
        {
            if (LoginFailed)
            {
                FaildLoginCount++;

                cout << "\nInvlaid Username/Password!";
                cout << "\nYou have " << (3 - FaildLoginCount)
                     << " Trial(s) to login.\n\n";
            }
            if (FaildLoginCount == 3)
            {
                cout << "\nYour are Locked after 3 faild trails \n\n";
                return false;
            }
            UserName = clsInputValidate::ReadString("User Name : ");
            PassWord = clsInputValidate::ReadString("Password : ");

            CurrentUser = clsUser::Find(UserName, PassWord);
            LoginFailed = CurrentUser.IsEmpty();

        } while (LoginFailed);

       CurrentUser.RegisterLogin();
        clsMainScreen::ShowMainMenue();
        return true;
    }

public:
    static bool ShowLoginScreen()
    {
        system("clear");                    
        _DrawScreenHeader("Login Screen");
        return _Login();
    }
};
