

#include "StudentAccount.h"

StudentAccount::StudentAccount(string accNum, string fname, string sname, string id, string contact,
    string em, string addr, string dob, double initDep, string branch, string pin)
    : Account(accNum, fname, sname, id, contact, em, addr, dob, "Student", initDep, branch, pin, initDep) {}

void StudentAccount::calculateInterest() {
    balance += balance * 0.03;
}