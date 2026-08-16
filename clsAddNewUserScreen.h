#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip> 
#include <cctype>
#include "clsUserScreen.h"
class clsAddNewUserScreen : protected clsUserScreen
{
private:
    static bool _ReadChoice(string msg = "")
    {
        cout << msg;
        char r;
        cin >> r;
        return (toupper(r) == 'Y');
    }
    static void _SetUserPermissions(clsUser &User)
    {
        User.SetPermission(0);
        if (_ReadChoice("\nDo u Want Give Full Acces? y/n?"))
        {
            User.SetPermission(clsUser::enPermissions::eAll);
        }
        else
        {
            cout << "Do you want  To Give Acces to: ";
            if (_ReadChoice("\nShow Client List ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eClientListe);
            }
            if (_ReadChoice("\n Add New Client  ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eAddNewClient);
            }
            if (_ReadChoice("\nDelete Client ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eDeleteClient);
            }
            if (_ReadChoice("\nUpdate Client ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eUpdateClient);
            }
            if (_ReadChoice("\nFind Client  ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eFindClient);
            }
            if (_ReadChoice("\n Transaction ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eTransaction);
            }
            if (_ReadChoice("\nManage Users ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eManageUsers);
            }
        }
    }

    static void _PrintResultOfAdd(clsUser::enSaveResults SaveResult, const clsUser &User)
    {
        switch (SaveResult)
        {
        case clsUser::enSaveResults::svSucceeded:
        {
            cout << "\nUser Added Successfully :-)\n";
            _PrintUser(User);
            break;
        }
        case clsUser::enSaveResults::svFailedEmptyObject:
        {
            cout << "\nError User was not saved because it's Empty";
            break;
        }
        case clsUser::enSaveResults::svFailedUserExists:
        {
            cout << "\nError User was not saved because User Name is used!\n";
            break;
        }
        case clsUser::enSaveResults::svCanceled:
        {
            cout << "\n The Operation is Canceled\n";
            break;
        }
        }
    }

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
        _PrintResultOfAdd(SaveResult, User);
    }
};
