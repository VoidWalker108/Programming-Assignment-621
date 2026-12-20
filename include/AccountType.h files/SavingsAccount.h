

#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H
#include "Account.h"
using namespace std;

class SavingsAccount : public Account {
    private:
    double interestRate = 0.05;

    public:
    SavingsAccount (string accNum, string fname, string sname, string id, string contact, 
    string em, string addr, string dob, double initDep, string branch, string pin);
    
    using Account::Account;
    void calculateInterest() override;

};
#endif