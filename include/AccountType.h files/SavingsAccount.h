

#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H
#include "Account.h"

class SavingsAccount : public Account {
    public:
    using Account::Account;
    void calculateInterest() override;

};
#endif