

#include "Reports.h"
#include <iostream>
#include <map>

using namespace std;

void Reports::generateDailyTransactionReport(const vector<Transaction>& transactions) {
    cout<< "Daily Transaction Report " << endl;
    for (const  auto& t : transactions) {
        cout << "Type: " << t.accType << ", Amount: " << t.amount <<
        ", Date: " << t.date << ", Description: " << t.description  << endl;


    }
}

void Reports::generateCustomerAccountSummary(const vector<Account*>& customers) {
    cout << "Customer Account Summary" << endl;

    for (const auto* acc : customers) {
        cout << "Account: " << acc->getAccountNumber() << ", Name: " << acc-> getFullName() <<
        ", Balance: " << acc->getBalance() << ", Type: " << acc->getAccountType() << endl;

    }
}


void Reports::generateBranchPerformanceReport(const vector<Branch>&  branches, const vector<Account*>& customers, const  vector<Transaction>& transactions) {
    cout << "Branch Performance Report" << endl;

    map<string, int>  branchAccounts;
    map<string, double> branchBalances;

    for (const auto* acc : customers) {
        string branch = acc->getBranchCode();
        branchAccounts[branch]++;
        branchBalances[branch] += acc->getBalance();

    }
    for (const auto& b : branches) {
         cout << "Branch: " << b.code << ",  Accounts: " <<  branchAccounts[b.code] << ", Total Balance: " <<branchBalances[b.code] << endl;
         
    }
}