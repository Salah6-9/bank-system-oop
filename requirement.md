
Client.txt File Struct
```
FirstName#//#LastName#Email#Phone#//#AccountNbr#//#Pincode#//#Balance
```
we read the line and transform it to object

[X]  class clsPerson
[X]   _FirstName
[X]    _LastName
[X]    _Email
[X]    _Phone
[X]    + get & set 

[X]  class clsBankClient : public clsPerson
[X] private:
[X]    enum enMode {EmptyMode =0, UpdateMode=1};
[X]    enMode _Mode;
[X]    string _AccountNbr
[X]    string _Pin
[X]    Float _Balance
    
[X]    - static clsBankClient _ConvertLineToClientObj(string line)
[X]    - static string _ConvertClientObjToLine(clsBankClient client)
[X]    -static  vector <clsBankClient> _LoadClientsDataFromFile()
[X]    - static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
[X]    - static clsBankClient _GetEmptyClient()

public:
[X]    + clsBankClient()  
[X]    + IsEmpty()
[X]    + Get & Set
[X]    + Print() all Clint info 
[X]    + clsBankClient Find(string AccountNbr)
[X]    + clsBankClient Find(string AccountNbr, string Pin)
[X]  + bool IsClientExist(string AccountNbr)
    






