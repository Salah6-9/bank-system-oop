
#include <iostream>
#include "clsBankClient.h"
#include "clsMainScreen.h"
using namespace std;
void Check(clsBankClient Client){
    if (!Client.IsEmpty())
    {
        cout << "\nClient Found :-)\n";
    } 
    else
    {
        cout << "\nClient Was not Found :-(\n";
    }
}
int main()

{
    string ClientFileName = "Clients.txt";
    string UserFileName = "Users.txt";

    clsMainScreen::ShowMainMenue(ClientFileName,UserFileName );

    
    return 0;
}