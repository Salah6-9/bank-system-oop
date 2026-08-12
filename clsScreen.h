#pragma once
#include <iostream>
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"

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
                 << setw(37) << internal << "" << "\t\t" <<clsUtil::RED << SubTitle<< clsUtil::RESET;
        }
        cout << "\n"
             << setw(37) << left << "" << clsUtil::YELLOW << "___________________________________________\n\n"
             << clsUtil::RESET;
    }
};