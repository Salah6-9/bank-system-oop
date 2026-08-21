
#include <iostream>
#include "../include/Screens/Shared/clsLoginScreen.h"
using namespace std;

int main()

{
    // File names are defined in BankSystemConfig.h
    bool Continue = true;
    while (Continue)
    {
        if(!clsLoginScreen::ShowLoginScreen())
            break;
    
    }
    
    return 0;
}
