

#ifndef CHEQUEACCOUNT_H
#define CHEQUEACCOUNT_H
#include "Account.h"
using namespace std;

class ChequeAccount : public Account {
    private:
    double interestRate = 0.02; //Example interest rate.


    public:
    ChequeAccount(string accNum, string fname, string sname, string id, string contact, string em, string addr, 
    string dob, string accType, double initDep, string branch, string pin, double bal );

        void calculateInterest() 
        override {
            balance += balance * interestRate; //Double check this**
        }
};

#endif
