#pragma once
#include <iostream>
#include "../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
#include "../Utilities/MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"
#include "../CORE/Global.h"
#include "../CORE/clsUser.h"
using namespace std;
class clsScreen
{

protected:
     static void _DrawScreenHeader(string Title, string SubTitle = "", string SubTitle2 = "")
     {
          cout << setw(37) << left << "" << clsUtil::YELLOW << "___________________________________________"
               << clsUtil::RESET;
          cout << "\n"
               << setw(37) << internal << "" << "\t\t" << clsUtil::CYAN << Title << clsUtil::RESET;
          if (SubTitle != "")
          {
               cout << "\n"
                    << setw(37) << internal << "" << "\t\t" << clsUtil::RED << SubTitle << clsUtil::RESET;
          }
          if (SubTitle2 != "")
          {
               cout << "\n"
                    << setw(37) << internal << "" << "\t\t" << clsUtil::GREEN << SubTitle2 << clsUtil::RESET;
          }
          cout << "\n"
               << setw(37) << left << "" << clsUtil::YELLOW << "___________________________________________\n"
               << clsUtil::RESET;

          cout << setw(37) << left << "" << "User : "<<CurrentUser.GetUserName()<<endl;
          cout << setw(37) << left << "" << "Date : "<<clsDate::DateToString(clsDate())<<endl;  
     }

 static bool CheckAccessRights(clsUser::enPermissions Permission)
    {
     
            if (!CurrentUser.CheckAccessPermission(Permission))
            {
                cout << "\t\t\t\t\t______________________________________";
                cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";   
                cout << "\n\t\t\t\t\t______________________________________\n\n";
                return false;
            }
            else
            {
                return true;
            }

    }
};
