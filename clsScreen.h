#pragma once
#include <iostream>
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"
#include "Global.h"
#include "clsUser.h"
using namespace std;

class clsScreen
{

protected:
     static void _DrawScreenHeader(string Title, string SubTitle = "")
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
          cout << "\n"
               << setw(37) << left << "" << clsUtil::YELLOW << "___________________________________________\n\n"
               << clsUtil::RESET;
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