

#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <string>
#include <random>

#include "Utils.h"

using namespace std;



class Account {
    protected:  //for account registration
    string accountNumber;
    string firstName;
    string surname;
    string idNumber;
    string contactNumber;
    string email;
    string address;
    string dateOfBirth;
    string accountType;
    double initialDeposit;
    string branchCode;
    string encryptedPin;
    double balance; 

    public:
    

    Account(string accNum, string fname, string sname, string id, string contact, string em, string addr, 
        string dob, string accType, double initDep, string branch, string pin, double bal);
        virtual ~Account() = default;

        // for getting the details
        string getAccountNumber() const { return accountNumber; }
        string getFullName() const { return firstName + " " + surname; }
        string getIDNumber() const { return idNumber; }
        string getContactNumber() const { return contactNumber; }   
        string getEmail() const { return email; }
        string getAddress() const { return address; }
        string getDateOfBirth() const { return dateOfBirth; }
        string getAccountType() const { return accountType; }
        double getBalance() const {return balance;}
        double getInitialDeposit() const { return initialDeposit; }
        string getBranchCode() const { return branchCode; }
        string getEncryptedPin() const { return encryptedPin; }
        string getFirstName() const { return firstName; }
        string getSurname() const { return surname; }



    virtual void deposit(double amount);
    virtual void withdraw(double amount);
    virtual void calculateInterest() = 0; //interest will be calc differently for different acc types.

    bool verifyPin(string pin);
    void setPin(std::string pin) {
        encryptedPin = encryptPin(pin); 
    }


    void display();
    string getAccountNumber();
    string getPIN();
    

     Account( const string& a) : accountNumber(a) {}
    string accNum() const {
         return accountNumber; }

    static string generateAccountNumber();
    
};
#endif