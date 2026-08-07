
Client.txt File Struct
```
FirstName#//#LastName#Email#Phone#//#AccountNbr#//#Pincode#//#Balance
```
we read the line and transform it to object

[X] 1 class clsPerson
[X]   _FirstName
[X]    _LastName
[X]    _Email
[X]    _Phone
[X]    + get & set 

[X]2 class clsBankClient : public clsPerson
[X] private:
[X]    enum enMode {EmptyMode =0, UpdateMode=1};
[X]    enMode _Mode;
[X]    string _AccountNbr
[X]    string _Pin
[X]    Float _Balance
    
[X]    - static clsBankClient _ConvertLineToClientObj(string line)
[X]    - static string _ConvertClientObjToLine(clsBankClient client)
[ ]    -static  vector <clsBankClient> _LoadClientsDataFromFile()
[ ]    - static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
[ ]    - void _Update()
[ ]  - void _AddDataLineToFile(string  stDataLine)
[X]    - static clsBankClient _GetEmptyClient()

public:
    + clsBankClient()  
    + IsEmpty()
    + Get & Set
    + Print() all Clint info 
    + clsBankClient Find(string AccountNbr)
    + clsBankClient Find(string AccountNbr, string Pin)
    + bool IsClientExist(string AccountNbr)
    



    




