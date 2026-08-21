#pragma once

#include <iostream>
#include "../../CORE/clsScreen.h"
#include <iomanip>
#include <cctype>
#include <fstream>
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../CORE/clsCurrency.h"
#include "../../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
class clsShowUpdateCurrencyRateScreen : protected clsScreen
{

private:
    static void _PrintCurrency(const clsCurrency &Currency)
    {
        cout << clsUtil::GREEN << "\nCurrency Card:\n";
        cout << clsUtil::YELLOW << "_____________________________";
        cout << clsUtil::GREEN << "\nCountry     : " << clsUtil::RESET << Currency.GetCountry();
        cout << clsUtil::GREEN << "\nCode        : " << clsUtil::RESET << Currency.GetCurrencyCode();
        cout << clsUtil::GREEN << "\nRate        : " << clsUtil::RESET << Currency.GetRate();
        cout << clsUtil::GREEN << "\n_____________________________";
    }

public:
    static void ShowUpdateCurrencyRateScreen()
    {
        _DrawScreenHeader("Update Currency Rate Screen");
        string Code = clsInputValidate::ReadString("Enter Currency Code: ");
        clsCurrency Currency = clsCurrency::FindByCode(Code);
        if (Currency.IsEmpty())
        {
            cout << "\nCurrency Not Found!\n";
            return;
        }
        _PrintCurrency(Currency);
        cout << "\nUpdate Currency Rate\n";
        cout << "========================\n";

        double NewRate = clsInputValidate::ReadPositiveDbleNumber("Enter New Rate: ");
        if (clsInputValidate::GetUserConfirmation() == 'Y')
        {
            Currency.UpdateRate(NewRate);
            LastUpdateInString = clsDate::GetSystemDateTimeString();
            std::ofstream MyFile(BankSystemConfig::LastUpdateCurrencyFileName, std::ios::out);
            if (MyFile.is_open())
            {
                MyFile << LastUpdateInString;
                MyFile.close();
            }
        }
        else
        {
            cout << "The Update Is Canceld";
        }
    }
};
