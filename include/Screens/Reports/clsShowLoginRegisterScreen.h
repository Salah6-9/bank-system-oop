#pragma once
#include <iostream>
#include "../../CORE/clsBankClient.h"
#include "../../CORE/clsScreen.h"
#include <iomanip>
#include "../../CORE/Global.h"
#include "../../CORE/BankSystemConfig.h"
#include "../../CORE/clsUser.h"
class clsShowLoginRegisterScreen : protected clsScreen
{
private:

    
    

    static void _PrintLoginLogRecordLine(clsUser::stLoginRegisterRecord LoginLog)
    {

        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << LoginLog.DateTime;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << LoginLog.Username;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(15) << left << LoginLog.PassWord;
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(20) << left << LoginLog.PermissionLevel;
    }

public:
    static void ShowLoginRegisterScreen()
    {

        if (!CheckAccessRights(clsUser::enPermissions::eLoginRegister))
        {
            return; // this will exit the function and it will not continue
        }
        vector<clsUser::stLoginRegisterRecord> vLogData = clsUser::GetLoginRegisterRecord();

        string SubTitle = "\t    (" + to_string(vLogData.size()) + ") Login Register(s).";
        string Title = "Login Register Screen";
        _DrawScreenHeader(Title, SubTitle);
        cout << clsUtil::YELLOW << "\n_______________________________________________________"
             << "_________________________________________\n"
             << clsUtil::RESET << endl;

        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(20) << "Date/Time";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(15) << "User Name";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(15) << "PassWord";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(20) << "Permission Level";


        cout << clsUtil::YELLOW << "\n_______________________________________________________"
             << "_________________________________________\n"
             << clsUtil::RESET << endl;

        if (vLogData.size() == 0)
        {
            cout << "\t\t\t\tNo Login Logs Available In the System!";
        }
        else
        {
            for (clsUser::stLoginRegisterRecord Log : vLogData)
            {
                _PrintLoginLogRecordLine(Log);
                cout << endl;
            }
        }

        cout << clsUtil::YELLOW << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;
        cout << clsUtil::YELLOW << "\n_______________________________________________________";
        cout << "_________________________________________\n";
    }
};
