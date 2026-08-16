
#include <iostream>
#include "clsLoginScreen.h"
using namespace std;

int main()

{
    string ClientFileName = "Clients.txt";
    string UserFileName = "Users.txt";
    bool Continue = true;
    while (Continue)
    {
        if(!clsLoginScreen::ShowLoginScreen(ClientFileName,UserFileName))
            break;
    
    }
    
    return 0;
}