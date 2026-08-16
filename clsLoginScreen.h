#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include <iostream>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../../MyLibrary/modules/MyFile.h"
#include "clsMainScreen.h"
#include "Global.h"
#include <iomanip>

class clsLoginScreen : protected clsScreen
{
private:
   
    static bool _Login(string ClientFileName, string UserFileName, string LogFileName)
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
            UserName = clsInputValidate::ReadString("UserName : ");
            PassWord = clsInputValidate::ReadString("Password : ");

            CurrentUser = clsUser::Find(UserName, PassWord, UserFileName);
            LoginFailed = CurrentUser.IsEmpty();

        } while (LoginFailed);

       CurrentUser.RegisterLogin(LogFileName);
        clsMainScreen::ShowMainMenue(ClientFileName, UserFileName);
        return true;
    }

public:
    static bool ShowLoginScreen(string ClientFileName, string UserFileName, string LogFileName = "LoginRegister.txt")
    {
        _DrawScreenHeader("Login Screen");
        return _Login(ClientFileName, UserFileName, LogFileName);
    }
};