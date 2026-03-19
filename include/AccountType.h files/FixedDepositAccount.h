

#ifndef FIXEDDEPOSITACCOUNT_H
#define FEXEDDEPOSITACCOUNT_H
#include "Account.h"

class FixedDepositAccount : public Account {
    public:
    using Account::Account;
    void calculateInterest() override;
};

#endif