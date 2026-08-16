
#include <iostream>
#include "clsLoginScreen.h"
using namespace std;

int main()

{
    string ClientFileName = "Clients.txt";
    string UserFileName = "Users.txt";
    while (true)
    {
       clsLoginScreen::ShowLoginScreen(ClientFileName,UserFileName );
    }
    
    return 0;
}