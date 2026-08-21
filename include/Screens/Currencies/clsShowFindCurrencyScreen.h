#pragma once

#include <iostream>
#include "../../CORE/clsScreen.h"
#include <iomanip>
#include <cctype>
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
#include "../../CORE/clsCurrency.h"
class clsShowFindCurrencyScreen : protected clsScreen{
private:
static void _PrintCurrency(const clsCurrency& Currency)
    {
        cout << clsUtil::GREEN<< "\nCurrency Card:\n";
        cout << clsUtil::YELLOW<< "_____________________________\n";
        cout << clsUtil::GREEN<< "\nCountry    : " << Currency.GetCountry();
        cout << clsUtil::GREEN<< "\nCode       : " << Currency.GetCurrencyCode();
        cout << clsUtil::GREEN<< "\nName       : " << Currency.GetCurrencyName();
        cout << clsUtil::GREEN<< "\nRate(1$) = : " << Currency.GetRate();

        cout << clsUtil::YELLOW<< "\n_____________________________\n";
        cout << clsUtil::RESET;

    }
public:
    static void ShowFindCurrencyScreen()
    {
        _DrawScreenHeader("Find Currency Screen");
        int choice = clsInputValidate::Read_num_in_range(1,2,"Find By: [1] Code or [2] Country? ");
        if(choice == 1){
            string CurrencyCode = clsInputValidate::ReadString("Enter Currency Code: ");
            clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
            if(Currency.IsEmpty()){
                cout << "Currency Not Found!\n";
            }
            else{
                cout << "Currency Found!\n";
                _PrintCurrency(Currency);
            }

        }
        else{
            string Country = clsInputValidate::ReadString("Enter  Country: ");
            clsCurrency Currency = clsCurrency::FindByCountry(Country);
            if(Currency.IsEmpty()){
                cout << "Currency Not Found!\n";
            }
            else{
                cout << "Currency Found!\n";
                _PrintCurrency(Currency);
            }
        }
        
    }
};
