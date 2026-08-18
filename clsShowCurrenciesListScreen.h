#pragma once
#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include "clsCurrency.h"
#include <vector>
#include "../../../MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"


class clsShowCurrenciesListScreen : protected clsScreen
{
private:
    static void _PrintCurrencyRecordLine(const clsCurrency &Currency)
    {
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(28) << left << Currency.GetCountry();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(4) << left << Currency.GetCurrencyCode();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(40) << left << Currency.GetCurrencyName();
        cout << clsUtil::RED << "| " << clsUtil::RESET << setw(7) << left << Currency.GetRate();
    }
    
public:
    static void ShowCurrenciesList()
    {
       
        
        vector<clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();
        string Title = "Currencies List Screen";
        clsDate lastUpdate(10,8,2026);
        string SubTitle = "( " + to_string(vCurrencies.size()) + " ) Currencies ";
         string SubTitle2 = "Last Update : " + clsDate::DateToString(lastUpdate);
        _DrawScreenHeader(Title,SubTitle,SubTitle2);
        cout << clsUtil::YELLOW << "\n__________________________________________________________________________________________________\n"
             << clsUtil::RESET << endl;

        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(28) << "Country";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(4) << "Code";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(40) << "Name";
        cout << clsUtil::RED << "| " << clsUtil::RESET << left << setw(7) << "Rate/(1$)";

        cout << clsUtil::YELLOW << "\n__________________________________________________________________________________________________\n"
             << clsUtil::RESET << endl;

        if (vCurrencies.size() == 0)
        {
            cout << "\t\t\t\tNo Currencies Available In the System!";
        }
        else
        {
            for (const clsCurrency &Currency : vCurrencies)
            {
                _PrintCurrencyRecordLine(Currency);
                cout << endl;
            }
        }

        cout << clsUtil::YELLOW << "\n__________________________________________________________________________________________________\n"
             << clsUtil::RESET << endl;
    }
};