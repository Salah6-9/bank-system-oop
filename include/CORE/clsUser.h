#pragma once
#include <iostream>
#include "../Utilities/MyLibrary/modules/MyString/MyStringOOP/clsString.h"
#include "../Utilities/MyLibrary/modules/MyInputValidation/clsInputValidate.h"
#include "../Utilities/MyLibrary/modules/MyUtility/clsUtil.h"
// #include "../Utilities/MyLibrary/modules/MyFile.h"
#include "../CORE/clsPerson.h"
#include "../Utilities/MyLibrary/MyLib.h"
#include <ctime>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>
#include "BankSystemConfig.h"

class clsUser : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode,
        AddMode
    };
    enMode _Mode;
    string _UserName;
    string _Password;
    int _Permissions;
    bool _MarkForDelete = false;
    string _PrepareLoginLogLine(string delm = "#//#") const
    {
        string line = "";
        line += clsDate::GetSystemDateTimeString() + delm;
        line += GetUserName() + delm;
        line += clsUtil::EncryptText(GetPassword()) + delm;
        line += to_string(GetPermission());

        return line;
    }
    static clsUser _ConvertLinetoUserObj(const string &line, const string &delm = "#//#")
    {
        vector<string> splitedValue = clsString::SplitEachWordInString(line, delm);
        if (splitedValue.size() < 7)
        {
            return GetEmptyUserObject();
        }
        return clsUser(enMode::UpdateMode, splitedValue[0], splitedValue[1],
                    splitedValue[2], splitedValue[3],
                    splitedValue[4], clsUtil::DecryptText(splitedValue[5]), stoi(splitedValue[6]));
    }
    static string _ConvertUserObjectToLine(clsUser user, string delm = "#//#")
    {

        string line = "";
        line += user.GetFirstName() + delm;
        line += user.GetLastName() + delm;
        line += user.GetEmail() + delm;
        line += user.GetPhone() + delm;
        line += user._UserName + delm;
        line += clsUtil::EncryptText(user._Password) + delm;
        line += to_string(user._Permissions);

        return line;
    }

    static void _SaveUsersDataToFile(vector<clsUser> &vUsers)
    {

        fstream MyFile;
        MyFile.open(BankSystemConfig::UserFileName, ios::out); // Overwrite Mode
        if (MyFile.is_open())
        {
            string DataLine;
            for (clsUser &user : vUsers)
            {
                if (!user._MarkForDelete)
                {

                    DataLine = _ConvertUserObjectToLine(user);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }

    static vector<clsUser> _LoadUsersDataFromFile()
    {

        vector<clsUser> vUsers;
        fstream MyFile;
        MyFile.open(BankSystemConfig::UserFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                if (clsString::TrimSpaces(Line).empty())
                    continue;
                clsUser u = _ConvertLinetoUserObj(Line, "#//#");
                if (!(u._Mode == enMode::EmptyMode))
                    vUsers.push_back(u);
            }
        }
        MyFile.close();

        return vUsers;
    }

    void _Update()
    {
        vector<clsUser> _vUsers = _LoadUsersDataFromFile();

        for (clsUser &u : _vUsers)
        {
            if (u._UserName == GetUserName())
            {
                u = *this;
                break;
            }
        }
        _SaveUsersDataToFile(_vUsers);
    }

    void _AddNew()
    {
        MyFile::AddDataLineToFile(_ConvertUserObjectToLine(*this), BankSystemConfig::UserFileName);
    }

public:
    static clsUser GetEmptyUserObject()
    {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
    enum enPermissions
    {
        eAll = -1,               // (11111111)
        eClientListe = 1 << 0,   // 1   (00000001)
        eAddNewClient = 1 << 1,  // 2   (00000010),
        eDeleteClient = 1 << 2,  // 4   (00000100)
        eUpdateClient = 1 << 3,  // 8   (00001000)
        eFindClient = 1 << 4,    // 16  (00010000)
        eTransaction = 1 << 5,   // 32  (00010000)
        eManageUsers = 1 << 6,   // 64  (00010000)
        eLoginRegister = 1 << 7, //// 128 (00010000)
        eCurrency = 1 << 8,     //// 256 (00010000)
    };

    clsUser(enMode Mode, string FirstName, string LastName, string Email,
            string Phone, string UserName, string Password, int Permission)
        : clsPerson(FirstName, LastName, Email, Phone)
    {
        _UserName = UserName;
        _Password = (Password);//koko
        _Permissions = Permission;
        _Mode = Mode;
    }
    bool MarkedForDeleted() const { return _MarkForDelete; }
    string GetUserName() const { return _UserName; }
    string GetPassword() const { return _Password; }
    int GetPermission() const { return _Permissions; }

    void SetUserName(string UserName) { _UserName = UserName; }
    void SetPassword(string Password) { _Password = Password; }
    void SetPermission(int Permission) { _Permissions = Permission; }

    bool IsEmpty() const { return _Mode == EmptyMode; }
    static bool IsUserExist(string UserName)
    {
        clsUser User = Find(UserName);
        return (!User.IsEmpty());
    }

    static clsUser Find(string UserName)
    {
        fstream MyFile;
        MyFile.open(BankSystemConfig::UserFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObj(Line);
                if (User._UserName == UserName)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return GetEmptyUserObject();
    }
    static clsUser Find(string UserName, string Password)
    {
        fstream MyFile;
        MyFile.open(BankSystemConfig::UserFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObj(Line);
                if (User._UserName == UserName && User._Password == Password)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return GetEmptyUserObject();
    }

    enum enSaveResults
    {
        svFailedEmptyObject = 0,
        svSucceeded = 1,
        svFailedUserExists = 2,
        svCanceled = 3
    };

    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
            return enSaveResults::svFailedEmptyObject;
        case enMode::UpdateMode:
            _Update();
            return enSaveResults::svSucceeded;
        case enMode::AddMode:
            if (IsUserExist(_UserName))
            {

                return enSaveResults::svFailedUserExists;
            }
            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

        default:
            return enSaveResults::svFailedEmptyObject;
        }
    }

    bool Delete()
    {

        bool IsDelete = false;
        vector<clsUser> _vUsers = _LoadUsersDataFromFile();
        for (clsUser &u : _vUsers)
        {
            if (u._UserName == GetUserName())
            {
                u._MarkForDelete = true;
                IsDelete = true;
                break;
            }
        }
        if (IsDelete)
        {
            _SaveUsersDataToFile(_vUsers);
            *this = GetEmptyUserObject();
        }
        return (IsDelete);
    }
    static clsUser GetNewUserObject(string UserName)
    {
        return clsUser(enMode::AddMode, "", "", "", "", UserName, "", 0);
    }

    static vector<clsUser> GetUsersList()
    {
        return _LoadUsersDataFromFile();
    }

    bool CheckAccessPermission(enPermissions PermissionsToCheck)
    {
        if (this->_Permissions == enPermissions::eAll)
            return true;

        return ((this->_Permissions & PermissionsToCheck) == PermissionsToCheck);
    }
    struct stLoginRegisterRecord
    {
        string DateTime;
        string Username;
        string PassWord;
        string PermissionLevel;
    };
    static stLoginRegisterRecord _ConvertLogLinetoRecord(const string &line, const string &delm = "#//#")
    {
        vector<string> splitedValue = clsString::SplitEachWordInString(line, delm);
        stLoginRegisterRecord LoginRegister;
        if (splitedValue.size() < 4)
        {
            cout << "The Line is Wrong";
            return LoginRegister;
        }
        LoginRegister.DateTime = splitedValue[0];
        LoginRegister.Username = splitedValue[1];
        LoginRegister.PassWord = clsUtil::DecryptText(splitedValue[2]);
        LoginRegister.PermissionLevel = splitedValue[3];
        return LoginRegister;
    }

    static vector<stLoginRegisterRecord> GetLoginRegisterRecord()
    {

        vector<stLoginRegisterRecord> vLoginRegisterRecord;
        fstream MyFile;
        MyFile.open(BankSystemConfig::LoginLogFileName, ios::in);
        if (MyFile.is_open())
        {
            string Line;
            stLoginRegisterRecord LoginRegister;
            while (getline(MyFile, Line))
            {
                if (clsString::TrimSpaces(Line).empty())
                    continue;
                LoginRegister = _ConvertLogLinetoRecord(Line);
                if (!LoginRegister.Username.empty())
                    vLoginRegisterRecord.push_back(LoginRegister);
            }
            MyFile.close();
        }

        return vLoginRegisterRecord;
    }

    void RegisterLogin()
    {
        string DataLine = _PrepareLoginLogLine();
        MyFile::AddDataLineToFile(DataLine, BankSystemConfig::LoginLogFileName);
    }


};
