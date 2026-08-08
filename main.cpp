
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

    clsBankClient Client1 = clsBankClient::Find("A102",ClientFileName);
    Check(Client1);
    
    Client1.Print();
    Client1.SetEmail("KH@gmail.com");
    Client1.SetFirstName("Salah Eddine");
    Client1.SetLastName("Djilali");
    Client1.Save(ClientFileName);
    Client1.Print();

    clsBankClient Client2 = clsBankClient::Find("A111",ClientFileName);
    Check(Client1);
    
    clsBankClient Client3 = clsBankClient::AddNewClient(ClientFileName);
    Check(Client1);

    
    return 0;
}