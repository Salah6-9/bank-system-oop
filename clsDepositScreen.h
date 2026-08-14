#pragma once
#include <iostream>
#include "clsClientScreen.h"
#include "../../../MyLibrary/MyLib.h"
#include "../../../MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../../../MyLibrary/modules/MyUtility/clsUtil.h"
#include "clsShowClientsList.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"

class clsDepositScreen : protected clsClientScreen {
    private:


    public:
    static void ShowDepositScreen(string ClientFileName){
        system("clear");
        _DrawScreenHeader("Deposit Screen");
        string AccountNbr =_ReadExistingAccountNumber(ClientFileName);
    }
};