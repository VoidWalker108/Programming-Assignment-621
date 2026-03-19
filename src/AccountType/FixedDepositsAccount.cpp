

#include "FixedDepositAccount.h"

void FixedDepositAccount::calculateInterest() {
    balance += balance * 0.08;
}