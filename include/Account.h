

#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <string>
#include <random>
using namespace std;



class Account {
    protected:
    string accountNumber;
    string accountType;
    string fullName;
    string pinEncrypted;
    double balance;
    string branchCode;

    public:
     Account( const string& a) : accountNumber(a) {}
    string accNum() const {
         return accountNumber; }

    Account(string acc ="", string accountType="", string name ="", string pin="", double balance =0, string branch ="");
    virtual void deposit(double amount);
    virtual void withdraw(double amount);
    virtual void calculateInterest() = 0;

    void display();
    string getAccountNumber();
    string getPIN();
    
    static string generateAccountNumber();
    
};
#endif