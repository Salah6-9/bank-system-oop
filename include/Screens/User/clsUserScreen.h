#pragma once
#include "../../CORE/clsScreen.h"
#include "../../CORE/clsUser.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
class clsUserScreen : protected clsScreen{protected:
    static void _PrintUser(const clsUser &User)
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
            if (_ReadChoice("\n Login and Register ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eLoginRegister);
            }
            if(_ReadChoice("\nCurrency Exchanges ? y/n?"))
            {
                User.SetPermission(User.GetPermission() | clsUser::enPermissions::eCurrency);
            }
        }
    }

    static string _ReadExistingUserName()
    {
        string UserName;
        do
        {
            UserName = clsInputValidate::ReadString("\nEnter The User Name? ");
            if (!clsUser::IsUserExist(UserName))
                cout << "\nThere is no User with this User Name!\n";
        } while (!clsUser::IsUserExist(UserName));
        return UserName;
    }

    static string _ReadNewUserName()
    {
        string UserName;
        do
        {
            UserName = clsInputValidate::ReadString("\nEnter The User Name? ");
            if (clsUser::IsUserExist(UserName))
                cout << "\nUser Name Is Already Used, Choose another one: ";
        } while (clsUser::IsUserExist(UserName));
        return UserName;
    }

      static void _PrintResultOfOperation(clsUser::enSaveResults SaveResult, const clsUser &User)
    {
        switch (SaveResult)
        {
        case clsUser::enSaveResults::svSucceeded:
        {
            cout << "\nOperation Successfully :-)\n";
            _PrintUser(User);
            break;
        }
        case clsUser::enSaveResults::svFailedEmptyObject:
        {
            cout << "\nError Operation was not performed because it's Empty";
            break;
        }
        case clsUser::enSaveResults::svFailedUserExists:
        {
            cout << "\nError Operation was not performed because User Name is used!\n";
            break;
        }
        case clsUser::enSaveResults::svCanceled:
        {
            cout << "\n The Operation is Canceled\n";
            break;
        }
        }
    }


    static void _ReadUserInfo(clsUser &User)
    {
        User.SetFirstName(clsInputValidate::ReadString("Please Enter First Name: "));
        User.SetLastName(clsInputValidate::ReadString("Please Enter Last Name: "));
        User.SetPhone(clsInputValidate::ReadString("Please Enter Phone : "));
        User.SetEmail(clsInputValidate::ReadString("Please Enter Email : "));
        User.SetPassword(clsInputValidate::ReadString("Please Enter Password : "));
    }
};
