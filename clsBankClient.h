#include <iostream>
#include "../../MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"
#include "../../MyLibrary/modules/MyString/MyStringOOP/clsString.h"
#include "clsPerson.h"

class clsBankClient : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1
    };
    enMode _Mode;
    string _AccountNbr;
    string _Pin;
    float _Balance;


static clsBankClient ConvertLinetoRecord(string line, string delm = " ")
{
    vector<string> splitedValue = clsString::SplitEachWordInString(line, delm);
    if (splitedValue.size() < 5)
    {
        cout << "\n[Warning] Corrupted record skipped: " << line << endl;
        return _GetEmptyClient();
    }
    return clsBankClient (enMode::UpdateMode,splitedValue[0],splitedValue[1],
                          splitedValue[2],splitedValue[3],
                          splitedValue[4],splitedValue[5],stod(splitedValue[6]));
}
    
static string ConvertClientToLine(clsBankClient clsClien, string delm = " ")
{

    string line = "";
    line += clsClien.GetFirstName() + delm;
    line += clsClien.GetLastName() + delm;
    line += clsClien.GetEmail() + delm;
    line += clsClien.GetPhone() + delm;
    line += clsClien._AccountNbr + delm;
    line += clsClien._Pin + delm;
    line += to_string(clsClien._Balance);

    return line;
}

static clsBankClient _GetEmptyClient ()
{
    return clsBankClient(enMode::EmptyMode,"","","","","","",0);
}
    

public:

    clsBankClient(enMode Mode,string FirstName , string LastName,string Email,
                         string Phone,string AccNbr,string PinCode,
                         float Balance)
                        : clsPerson(FirstName, LastName, Email, Phone),
                          _Mode(Mode),
                          _AccountNbr(AccNbr),
                          _Pin(PinCode),
                          _Balance(Balance)
                        {
                        }
                         
};
