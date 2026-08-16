#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"

class clsUserScreen : protected clsScreen
{
protected:
  static void _PrintUser(const clsUser& User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.GetFirstName();
        cout << "\nLastName    : " << User.GetLastName();
        cout << "\nFull Name   : " << User.GetFullName();
        cout << "\nEmail       : " << User.GetEmail();
        cout << "\nPhone       : " << User.GetPhone();
        cout << "\nUser Name   : " << User.GetUserName();
        cout << "\nPassword    : " << User.GetPassword();
        cout << "\nPermission  : " << User.GetPermission();
        cout << "\n___________________\n";
    }

    static string _ReadExistingUserName(const string& UsersFileName)
    {
        string UserName;
        do {
            UserName = clsInputValidate::ReadString("\nEnter The User Name? ");
            if (!clsUser::IsUserExist(UserName, UsersFileName))
                cout << "\nThere is no User with this User Name!\n";
        } while (!clsUser::IsUserExist(UserName, UsersFileName));
        return UserName;
    }

    static string _ReadNewUserName(const string& UsersFileName)
    {
        string UserName;
        do {
            UserName = clsInputValidate::ReadString("\nEnter The User Name? ");
            if (clsUser::IsUserExist(UserName, UsersFileName))
                cout << "\nUser Name Is Already Used, Choose another one: ";
        } while (clsUser::IsUserExist(UserName, UsersFileName));
        return UserName;
    }

    static void _ReadUserInfo(clsUser& User)
    {
        User.SetFirstName(clsInputValidate::ReadString("Please Enter First Name: "));
        User.SetLastName(clsInputValidate::ReadString("Please Enter Last Name: "));
        User.SetPhone(clsInputValidate::ReadString("Please Enter Phone : "));
        User.SetEmail(clsInputValidate::ReadString("Please Enter Email : "));
        User.SetPassword(clsInputValidate::ReadString("Please Enter Password : "));
    }
};