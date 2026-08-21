#pragma once
#include <iostream>
#include <iomanip>
#include "../../CORE/clsScreen.h"
#include "../../Utilities/MyLibrary/MyLib.h"
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
#include "../../CORE/Global.h"
#include "../../Screens/Currencies/clsShowCurrenciesListScreen.h"
#include "../../Screens/Currencies/clsShowFindCurrencyScreen.h"
#include "../../Screens/Currencies/clsShowUpdateCurrencyRateScreen.h"
#include "../../Screens/Currencies/clsShowCurrencyCalculatorScreen.h"
class clsShowCurrencyMainScreen : protected clsScreen
{
private:
    enum enCurrencyMainScreenOption
    {
        enListCurrencies = 1,
        enFindCurrency,
        enUpdateCurrency,
        enCurrencyCalculator,
        enBackToMainMenu,
    };
    static short _GetCurrencyChoice()
    {
        int choice = MyLib::Read_num_in_range("Enter your choice (1-5): ", 1, 5);
        return choice;
    }
    
    static void _RunCurrencyChoice(enCurrencyMainScreenOption choise)
    {
        system("clear");
        switch (choise)
        {
        case enCurrencyMainScreenOption::enListCurrencies:
        {
            _ShowListCurrenciesScreen();
            _GoBackToCurrencyMenu();
            break;
        }

        case enCurrencyMainScreenOption::enFindCurrency:
        {

            _ShowFindCurrencyScreen();
            _GoBackToCurrencyMenu();
            break;
        }
        case enCurrencyMainScreenOption::enUpdateCurrency:
        {

            _ShowUpdateCurrencyScreen();
            _GoBackToCurrencyMenu();
            break;
        }
        case enCurrencyMainScreenOption::enCurrencyCalculator:
        {

            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyMenu();
            break;
        }
        case enCurrencyMainScreenOption::enBackToMainMenu:
        {
            return;
        }
        }
    }


    static void _GoBackToCurrencyMenu()
    {
        MyLib::PauseAndClearScreen();
        ShowCurrencyMenuScreen();
    }
   static void _ShowListCurrenciesScreen()
   {
        system("clear");
        clsShowCurrenciesListScreen::ShowCurrenciesList();
   }
   static void _ShowFindCurrencyScreen()
   {
     system("clear");
        clsShowFindCurrencyScreen::ShowFindCurrencyScreen();
   }
   static void _ShowUpdateCurrencyScreen()
   {
     system("clear");
        clsShowUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
   }
   static void _ShowCurrencyCalculatorScreen()
   {
     system("clear");
     clsShowCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    
   }

public:
static void ShowCurrencyMenuScreen() 
{
    system("clear");
            if (!CheckAccessRights(clsUser::enPermissions::eCurrency))
        {
             return;// this will exit the function and it will not continue
        }

    _DrawScreenHeader("Currency Menu Screen");

    cout << setw(37) << left << ""
         << clsUtil::YELLOW << "===========================================\n"
         << clsUtil::RESET;

    cout << setw(37) << left << ""
         << clsUtil::CYAN << "            Currency Menu             \n"
         << clsUtil::RESET;

    cout << setw(37) << left << ""
         << clsUtil::YELLOW << "===========================================\n"
         << clsUtil::RESET;

    cout << setw(37) << left << ""
         << clsUtil::GREEN << "\t[1] " << clsUtil::RESET
         << "List Currencies.\n";

    cout << setw(37) << left << ""
         << clsUtil::GREEN << "\t[2] " << clsUtil::RESET
         << "Find Currency.\n";

    cout << setw(37) << left << ""
         << clsUtil::RED << "\t[3] " << clsUtil::RESET
         << "Update Currency.\n";

    cout << setw(37) << left << ""
         << clsUtil::MAGENTA << "\t[4] " << clsUtil::RESET
         << "Currency Calculator.\n";

    cout << setw(37) << left << ""
         << clsUtil::CYAN << "\t[5] " << clsUtil::RESET
         << "Back to Main Menu.\n";

    cout << setw(37) << left << ""
         << clsUtil::YELLOW << "===========================================\n"
         << clsUtil::RESET;

    _RunCurrencyChoice(
        static_cast<enCurrencyMainScreenOption>(_GetCurrencyChoice()));

}
};
