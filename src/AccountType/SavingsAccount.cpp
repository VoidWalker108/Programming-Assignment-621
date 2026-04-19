

#include "SavingsAccount.h"

SavingsAccount::SavingsAccount(string accNum, string fname, string sname, string id, string contact,
    string em, string addr, string dob, double initDep, string branch, string pin)
    : Account(accNum, fname, sname, id, contact, em, addr, dob, "Savings", initDep, branch, pin, initDep) {}

void SavingsAccount::calculateInterest() {
    balance += balance * 0.05;
}