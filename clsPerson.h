#include <iostream>
#include "../../MyLibrary/modules/MyDate/MyDateOOP/clsDate.h"
#include "../../MyLibrary/modules/MyString/MyStringOOP/clsString.h"

class clsPerson {
    private:
        string _FirstName ;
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
        string GetFirstName () {   return _FirstName; };
        string GetLastName () {   return _LastName; };
        string GetEmail () {   return _Email; };
        string GetPhone () {   return _Phone; };

        void SetFirstName(string FirstName) { _FirstName = FirstName ;};
        void SetLastName(string LastName) { _FirstName = LastName ;}; 
        void SetPhone(string Phone) { _FirstName = Phone ;}; 
        void SetEmail(string Email) { _FirstName = Email ;}; 




        

};