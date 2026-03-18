

#include "Account.h"
#include <iostream>
using namespace std;

string decrypt(const string &input) {
    string decrypt = input;
    for (char c : decrypt) decrypt.push_back(c-3);
    return decrypt;

}

Account::Account( string acc, string name, string pin, double bal, string branch) {
    accountNumber = acc;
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