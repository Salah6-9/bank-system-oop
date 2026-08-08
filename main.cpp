
//ProgrammingAdvices.com
//Mohmammed Abu-Hadhoud
#include <iostream>
#include "clsBankClient.h"
using namespace std;
int main()

{
    string ClientFileName = "Clients.txt";

    clsBankClient Client1 = clsBankClient::Find("A102",ClientFileName);
    if (!Client1.IsEmpty())
    {
        cout << "\nClient Found :-)\n";
    } 
    else
    {
        cout << "\nClient Was not Found :-(\n";
    }
    
    Client1.Print();
    Client1.SetEmail("KH@gmail.com");
    Client1.SetFirstName("Salah Eddine");
    Client1.SetLastName("Djilali");
    Client1.Save(ClientFileName);
    Client1.Print();

    clsBankClient Client2 = clsBankClient::Find("A111",ClientFileName);
    if (!Client2.IsEmpty())
    {
        cout << "\nClient Found :-)\n";
    } 
    else
    {
        cout << "\nClient Was not Found :-(\n";
    }
    Client2.Print();
    Client2.UpdateClient();
    Client2.Print();
    
    return 0;
}