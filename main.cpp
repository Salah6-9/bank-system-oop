
//ProgrammingAdvices.com
//Mohmammed Abu-Hadhoud
#include <iostream>
#include "clsBankClient.h"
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

    // clsBankClient Client1 = clsBankClient::Find("A109",ClientFileName);
    // Client1.DeleteClient();
    // Check(Client1);
    // Client1.Print();
    // clsBankClient::DeleteClient(ClientFileName);
    // Check(Client1);

    clsBankClient::ShowClientsList(ClientFileName);

    // clsBankClient Client2 = clsBankClient::Find("A300",ClientFileName);
    // Check(Client2);
    // Client2.Print();
    // Client2.DeleteClient();
    // Check(Client2);
    // Client2.Print();
    
    // clsBankClient Client3 = clsBankClient::AddNewClient(ClientFileName);
    // Check(Client1);

    
    return 0;
}