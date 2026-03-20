

#include "Account.h"
#include "SavingsAccount.h"
#include "FixedDepositAccount.h"    
#include "StudentAccount.h"
#include "ChequeAccount.h"
#include "Branch.h"
#include <iostream>
using namespace std;

string decrypt(const string &input) {
    string decrypt = input;
    for (char c : decrypt) decrypt.push_back(c-3);
    return decrypt;

}


int accType(string accType) {
    if (accType == "Savings") accType = "Sav";
    else if (accType == "FixedDeposit") accType = "FD";
    else if (accType == "Student") accType = "Std";
    else if (accType == "Cheque") accType = "Chq";
    else return 0;

}

int accNumGen(string accType) {

    auto branches = Branch().getBranchCode();

    string prefix = accType.substr(0, 3);
    string middle = branches.substr(0, 3);
    string accNum = prefix + middle + to_string(rand() % 10000);

}
    Account::Account( string accNum, string accType, string name, string pin, double bal, string branch) {
    accountNumber = accNum;
    accountType = accType;
    fullName = name;
    pinEncrypted = pin;
    balance = bal;
    branchCode = branch;
}




void Account::deposit(double amount) { balance += amount;}
void Account::withdraw (double amount) {
    if (amount <= balance) balance -= amount;
    else cout << "Insufficient Funds!" << endl;

}

void Account::display() {
    cout<< "Account: " << accountNumber << " |  Name: " << fullName
        << "  |  Balance: " << balance << endl;
}

string Account::getAccountNumber() {
    return accountNumber;
}
string Account:: getPIN() {
    return decrypt(pinEncrypted);
}