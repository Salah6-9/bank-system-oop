#pragma once
#include "clsBankClient.h"
#include "clsScreen.h"
#include "Global.h"
#include <iomanip>
#include <iostream>
#include <fstream>
#include <vector>
#include "BankSystemConfig.h"
#include "../Utilities/MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"
#include "../Utilities/MyLibrary/modules/MyString/MyStringOOP/clsString.h"
#include "../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
// #include "../Utilities/MyLibrary/modules/MyFile.h"
#include "../Utilities/MyLibrary/MyLib.h"
class clsCurrency{private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
    };
    enMode _Mode;

    string _Country;      // Read Only Mode
    string _CurrencyCode; // Read Only Mode
    string _CurrencyName; // Read Only Mode
    double _Rate;

    static string _ConvertCurrencyObjectToLine(clsCurrency clsCurrency, string delm = "#//#")
    {

        string line = "";
        line += clsCurrency.GetCountry() + delm;
        line += clsCurrency.GetCurrencyCode() + delm;
        line += clsCurrency.GetCurrencyName() + delm;
        line += to_string(clsCurrency.GetRate());

        return line;
    }

    static clsCurrency _ConvertLinetoCurrencyObject(string line, string delm = "#//#")
    {
        vector<string> splitedValue = clsString::SplitEachWordInString(line, delm);
        if (splitedValue.size() < 4)
        {
            return _GetEmptyClientObject();
        }
        return clsCurrency(enMode::UpdateMode, splitedValue[0], splitedValue[1],
                           splitedValue[2], stod(splitedValue[3]));
    }

    static vector<clsCurrency> _LoadCurrencyDataFromFile()
    {

        vector<clsCurrency> vCurrency;
        fstream MyFile;
        MyFile.open(BankSystemConfig::CurrencyFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            int i = 0;
            while (getline(MyFile, Line))
            {
                if (clsString::TrimSpaces(Line).empty())
                    continue;
                clsCurrency c = _ConvertLinetoCurrencyObject(Line, "#//#");
                if (!(c._Mode == enMode::EmptyMode))
                    vCurrency.push_back(c);

                i++;
            }
        }
        MyFile.close();

        return vCurrency;
    }

    static void _SaveCurrencyDataToFile(vector<clsCurrency> &vCurrencies)
    {

        fstream MyFile;
        MyFile.open(BankSystemConfig::CurrencyFileName, ios::out); // Overwrite Mode
        if (MyFile.is_open())
        {
            string DataLine;
            for (clsCurrency &c : vCurrencies)
            {
                DataLine = _ConvertCurrencyObjectToLine(c);
                MyFile << DataLine << endl;
            }
            MyFile.close();
        }
    }
    static clsCurrency _GetEmptyClientObject()
    {
        return clsCurrency(enMode::EmptyMode, "", "", "", 0);
    }

    void _Update()
    {
        vector<clsCurrency> _vCurrency = _LoadCurrencyDataFromFile();

        for (clsCurrency &c : _vCurrency)
        {
            if (c._CurrencyCode == GetCurrencyCode())
            {
                c = *this;
                break;
            }
        }
        _SaveCurrencyDataToFile(_vCurrency);
    }

public:
    clsCurrency(enMode Mode, string Country, string CountryCode, string CurrencyName, double ExchangeRate)
    {
        _Mode = Mode;
        _Country = Country;
        _CurrencyCode = CountryCode;
        _CurrencyName = CurrencyName;
        _Rate = ExchangeRate;
    }
    clsCurrency()
    {
        *this = _GetEmptyClientObject();
    }
    bool IsEmpty()
    {
        return _Mode == EmptyMode;
    }
    bool IsUpdated()
    {
        return _Mode == UpdateMode;
    }
    string GetCountry() const { return _Country; }
    string GetCurrencyCode() const { return _CurrencyCode; }
    string GetCurrencyName() const { return _CurrencyName; }
    double GetRate() const { return _Rate; }

    void UpdateRate(double NewRate)
    {
        _Rate = NewRate;
        _Update();
    }

    static clsCurrency FindByCode(string CurrencyCode)
    {
        CurrencyCode = clsString::AllLettersToUpper(CurrencyCode);
        fstream MyFile;
        MyFile.open(BankSystemConfig::CurrencyFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
                if (clsString::AllLettersToUpper(Currency.GetCurrencyCode()) == CurrencyCode)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmptyClientObject();
    }

    static clsCurrency FindByCountry(string Country)
    {
        Country = clsString::AllLettersToUpper(Country);
        fstream MyFile;
        MyFile.open(BankSystemConfig::CurrencyFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
                if (clsString::AllLettersToUpper(Currency.GetCountry()) == Country)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmptyClientObject();
    }

    static bool IsCurrencyExist(string CurrencyCode)
    {
        clsCurrency currency = FindByCode(CurrencyCode);
        return !(currency.IsEmpty());
    }

    static vector<clsCurrency> GetCurrenciesList()
    {
        return _LoadCurrencyDataFromFile();
    }
 

    float ConvertToUSD(float Amount) const
    {
        return (float)(Amount / _Rate);
    }

    float ConvertToOtherCurrency(float Amount ,const clsCurrency &Currency2) const
    {
        float AmountInUSD = ConvertToUSD(Amount);
        if (Currency2.GetCurrencyCode() == "USD")
            return AmountInUSD;
        return (float)(AmountInUSD * Currency2.GetRate());
    }
};
