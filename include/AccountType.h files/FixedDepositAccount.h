
#ifndef FIXEDDEPOSITACCOUNT_H
#define FIXEDDEPOSITACCOUNT_H



#include "Account.h"


class FixedDepositAccount : public Account {
private:
    double interestRate = 0.07;


public:
    FixedDepositAccount(std::string accNum, std::string fname, std::string sname, std::string id, std::string contact, 
        std::string em, std::string addr, std::string dob, string accType, double initDep, std::string branch, std::string pin, double bal);
    void calculateInterest() override;
};


#endif

