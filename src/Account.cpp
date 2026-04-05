

#include "Account.h"
#include "SavingsAccount.h"
#include "FixedDepositAccount.h"    
#include "StudentAccount.h"
#include "ChequeAccount.h"
#include "Branch.h"
#include <iostream>
#include <cstdlib>  
#include <ctime>   
using namespace std;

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


string accNumGen(string accType /* accNum - unused for now */) {  // Changed return type to string; commented out unused param
    // Seed rand once at program start (e.g., in main) if not already done
    srand(time(0));
    
    auto branches = Branch().getBranchCode();  // Assumes default Branch has data; consider passing a specific branch
    
    string prefix = accType.substr(0, 3);
    string middle = branches.substr(0, 3);
    string generatedAccNum = prefix + middle + to_string(rand() % 10000);
    
    return generatedAccNum;  // Return the generated string
}


    Account::Account( string generatedAccNum, string accType, string name, string pin, double bal, string branch) {
    accountNumber = generatedAccNum;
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

string getNumGen(string accNum) {
    string num = accNum.substr(11, 4);
    return num;
}



