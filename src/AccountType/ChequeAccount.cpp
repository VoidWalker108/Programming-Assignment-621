

#include "ChequeAccount.h"
using namespace std;

ChequeAccount::ChequeAccount(string accNum, string fname, string sname, string id, string contact, string em, string addr, 
        string dob, string accType, double initDep, string branch, string pin, double bal) 
    : Account(accNum, fname, sname, id, contact, em, addr, dob, accType,  initDep, branch, pin, bal) {}


    void ChequeAccount::calculateInterest() {
        balance += balance * 0.02; //Non specific interest rate (random value)
    }