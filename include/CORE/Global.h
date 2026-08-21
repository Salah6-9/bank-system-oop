#pragma once
#include <iostream>
#include <fstream>
#include "clsUser.h"
#include "BankSystemConfig.h"
#include "../Utilities/MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"

inline clsUser CurrentUser = clsUser::GetEmptyUserObject();
inline clsDate LastUpdate;

inline string _LoadLastUpdateFromFile()
{
    std::ifstream MyFile(BankSystemConfig::LastUpdateCurrencyFileName);
    std::string value;
    if (MyFile.is_open())
    {
        std::getline(MyFile, value);
        MyFile.close();
    }
    return value;
}

inline string LastUpdateInString = _LoadLastUpdateFromFile();