

#include "Customer.h"
#include <cstdlib>

Customer::Customer(string accountNum, string name, int id, int contact, 
    string mail, string addr, int dob, string accType, string branch, int p) {
    accountNumber = accountNum;
    fullName = name;
    idNumber = id;
    contactNumber = contact;
    email = mail;
    address = addr;
    dateOfBirth = dob;
    accountType = accType;
    branchCode = branch;
    pin = p;

}

int accountLogin(string accNum, int p) {
    
}