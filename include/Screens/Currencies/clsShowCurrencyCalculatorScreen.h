#pragma once

#include <iostream>
#include "../../CORE/clsScreen.h"
#include <iomanip>
#include <cctype>
#include "../../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../CORE/clsCurrency.h"
#include "../../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
class clsShowCurrencyCalculatorScreen : protected clsScreen{private:
    static void _PrintCurrencyCard(const clsCurrency &Currency, string msg = "\nCurrency Card:\n")
    {
        cout << clsUtil::GREEN << msg;
        cout << clsUtil::YELLOW << "\n_____________________________";
        cout << clsUtil::GREEN << "\nCountry     : " << clsUtil::RESET << Currency.GetCountry();
        cout << clsUtil::GREEN << "\nCode        : " << clsUtil::RESET << Currency.GetCurrencyCode();
        cout << clsUtil::GREEN << "\nRate        : " << clsUtil::RESET << Currency.GetRate();
        cout << clsUtil::YELLOW << "\n_____________________________\n";
    }

    static void _PrintCalculationsResults(float Amount, const clsCurrency& Currency1, const clsCurrency& Currency2)
    {
        _PrintCurrencyCard(Currency1, "Convert From:");
        float AmountInUSD = Currency1.ConvertToUSD(Amount);
        cout << Amount << " " << Currency1.GetCurrencyCode()
             << " = " << AmountInUSD << " USD\n";

        if (Currency2.GetCurrencyCode() == "USD")
            return;

        cout << "\nConverting from USD to:\n";
        _PrintCurrencyCard(Currency2, "To:");
        float AmountInCurrency2 = Currency1.ConvertToOtherCurrency(Amount, Currency2);
        cout << Amount << " " << Currency1.GetCurrencyCode()
             << " = " << AmountInCurrency2 << " " << Currency2.GetCurrencyCode() << endl;
    }

public:
    static void ShowCurrencyCalculatorScreen()
    {
        _DrawScreenHeader("Currency Calculator Screen");
        char more = 'y';

        do
        {
            clsCurrency Currency1, Currency2;

            do
            {
                string Code1 = clsInputValidate::ReadString("Enter Currency1 Code: ");
                string Code2 = clsInputValidate::ReadString("Enter Currency2 Code: ");
                Currency1 = clsCurrency::FindByCode(Code1);
                Currency2 = clsCurrency::FindByCode(Code2);

                if (Currency1.IsEmpty() || Currency2.IsEmpty())
                {
                    cout << "\nOne or both currencies not found!\n";
                }
            } while (Currency1.IsEmpty() || Currency2.IsEmpty());

            float Amount = clsInputValidate::ReadPositiveDbleNumber("Enter Amount To Exchange: ");
            _PrintCalculationsResults(Amount, Currency1, Currency2);

            more = clsInputValidate::GetUserConfirmation("\n\nDo You Want to continue? (y/n): ");
        } while (more == 'Y' || more == 'y');
    }
};
