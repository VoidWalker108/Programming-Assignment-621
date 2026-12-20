

#ifndef STUDENTACCOUNT_H
#define STUDENTACCOUNT_H
#include "Account.h"

using namespace std;

class StudentAccount : public Account {
    private:
    double interestRate = 0.03;

    public:
    StudentAccount(string accNum, string fname, string sname, string id, string contact, 
    string em, string addr, string dob, double initDep, string branch, string pin);

    void calculateInterest() override;
};

#endif 