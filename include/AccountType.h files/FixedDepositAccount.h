

#ifndef FIXEDDEPOSITACCOUNT_H
#define FEXEDDEPOSITACCOUNT_H
#include "Account.h"
using namespace std;

class FixedDepositAccount : public Account {
    private:
    double interestRate = 0.07;

    public:
    FixedDepositAccount(string accNum, string fname, string sname, string id, string contact, 
    string em, string addr, string dob, double initDep, string branch, string pin);
    using Account::Account;
    void calculateInterest() override;
};

#endif