

#include "Account.h"
#include "Utils.h"
#include "Branch.h"
#include <iostream>
#include <stdexcept>
 
using namespace std;

 Account::Account( string accNum, string fname, string sname, string id, string contact, string em, string addr, 
    string dob, string accType, double initDep, string branch, string pin, double bal ) {
    accountNumber = accNum;
    firstName = fname;
    surname = sname;
    idNumber = id;
    contactNumber = contact;
    email = em;
    address = addr;
    dateOfBirth = dob;
    accountType = accType;
    initialDeposit = initDep;
    branchCode = branch;
    encryptedPin = encryptPin(pin);
    balance = bal;
    //Account creation  
}



void Account::deposit(double amount) {
     balance += amount;
    }

void Account::withdraw (double amount) {
    if (amount <= balance) {
    balance -= amount;
    }
    else cout << "Insufficient Funds!" << endl; //Can also add to run when a runtime error occurs.

}


bool Account::verifyPin(string pin){
    return decryptPin(encryptedPin) == pin;
}




string Account::generateAccountNumber() {
    static int counter = 1000;
    counter++;
    return "ACC" + to_string(counter);
}

string decrypt(const string &input) {
    string decrypt = input;
    for (char c : decrypt) decrypt.push_back(c-3);
    return decrypt;

}


string accType(string accType) {
    if (accType == "Savings") accType = "Sav";
    else if (accType == "FixedDeposit") accType = "FD";
    else if (accType == "Student") accType = "Std";
    else if (accType == "Cheque") accType = "Chq";
    else accType = "Invalid";  // Or handle error
    return accType;
}



void Account::display() {
    cout<< "Account: " << accountNumber << " |  Name: " << firstName + " " + surname
        << "  |  Balance: " << balance << endl;
}


string Account::getAccountNumber() {
    return accountNumber;
}
string Account:: getPIN() {
    return decrypt(encryptedPin);
}

string getNumGen(string accNum) {
    string num = accNum.substr(11, 4);
    return num;
}



