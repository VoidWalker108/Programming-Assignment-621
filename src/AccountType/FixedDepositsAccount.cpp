

#include "FixedDepositAccount.h"

FixedDepositAccount::FixedDepositAccount(std::string accNum, std::string fname, std::string sname, std::string id, std::string contact, std::string em, std::string addr,
     std::string dob, string accType,  double initDep, std::string branch, std::string pin, double bal)
    : Account(accNum, fname, sname, id, contact, em, addr, dob, accType, initDep, branch, pin, bal) {}



void FixedDepositAccount::calculateInterest() {
    balance += balance * 0.07;
}

