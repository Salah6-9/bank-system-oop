#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include <iostream>
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "clsMainScreen.h"
#include "Global.h"
#include <iomanip>

class clsLoginScreen : protected clsScreen
{
private:
    static void _Login(string ClientFileName,string UserFileName){
        
        bool LoginFailed = false ;
        string UserName , PassWord;
        
        do
        {
            if(LoginFailed)
                cout << "\nInvalid Username/Password\n";

            UserName = clsInputValidate::ReadString("UserName : ");
            PassWord = clsInputValidate::ReadString("Password : ");
            
            CurrentUser = clsUser::Find(UserName,PassWord,UserFileName) ;
            LoginFailed = CurrentUser.IsEmpty();           
        
        } while (LoginFailed);
        clsMainScreen::ShowMainMenue(ClientFileName,UserFileName);
        
    }

public:
    static void ShowLoginScreen(string ClientFileName,string UserFileName)
    {
       _DrawScreenHeader("Login Screen");
        _Login(ClientFileName,UserFileName);
       
    }
};