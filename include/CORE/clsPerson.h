#pragma once
#include <iostream>
#include "../Utilities/MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"
#include "../Utilities/MyLibrary/modules/MyString/MyStringOOP/clsString.h"
class clsPerson {    private:        string _FirstName ;
        string _LastName ;
        string _Email;
        string _Phone;
    public:
        // Constrictor
        clsPerson (string FirstName , string LastName,string Email, string Phone){
            _FirstName = FirstName;
            _LastName = LastName;
            _Email = Email ; 
            _Phone = Phone;
        }
        //get 
        string GetFirstName () const {return _FirstName; };
        string GetLastName ()  const {return _LastName; };
        string GetEmail ()     const {return _Email; };
        string GetPhone ()     const {return _Phone; };
        string GetFullName()const  {return _FirstName +" " +_LastName;}
        void SetFirstName(string FirstName) { _FirstName = FirstName ;};
        void SetLastName(string LastName)   { _LastName = LastName ;}; 
        void SetPhone(string Phone)         { _Phone = Phone ;}; 
        void SetEmail(string Email)         { _Email = Email ;}; 




        

};
