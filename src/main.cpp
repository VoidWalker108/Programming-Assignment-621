

#include <iostream>
#include <vector>
#include "Teller.h"
#include "SavingsAccount.h"
#include "Branch.h"
#include "Transaction.h"
using namespace std;

int main() {
    vector<Teller> tellers;
    vector<Account*> accounts;
    vector<Branch> branches;
    vector<Transaction> transactions;
    
    //Demo teller(with list in Teller.cpp) and branches
    auto tellerList = Teller().getTellers();
        for (auto &t : tellerList) tellers.push_back(t);

    branches.push_back({"BR001", "Durban Central", "Durban"});
    branches.push_back({"BR002", "Johannesburg North", "Johannesburg"});
    branches.push_back({"BR003", "Cape Town West", "Cape Town"});

    cout << "=== Multi-Branch Banking Management System ===" << endl;
    cout << "Login Teller ID: ";
    
    string id, pass;
    cin >> id;
    cout << "Password: ";
    cin >> pass;

    bool authenticated = false;
    for (auto &t : tellers) {
        if (t.authenticate (id, pass)) {
            authenticated = true;
            cout << "Welcome, " << t.getName() << "!" << endl;
            break;
        }
    }

    if (!authenticated) {
        cout << "Invalid credentials!" << endl;
        return 0;
    }

    //Example account registration
    SavingsAccount *acc1 = new SavingsAccount("ACC-BR001-10001", "Alice Smith", "12345", 5000, "BR001");
    accounts.push_back(acc1);

    //transaction example
    Transaction tr(acc1-> getAccountNumber(), "Deposit", 5000);
    transactions.push_back(tr);

    //Reports
    cout << "\n--- Branches ---"  << endl;
    for (auto &b : branches) {
        cout << b.branchCode << " | " << b.branchName << " | " << b.location << endl;

    }

    cout << "\n--- Accounts ---" << endl;
    for (auto &a : accounts) a-> display();

    cout << "\n--- Transactions ---" << endl;
    for (auto &tr : transactions) tr.display();

    return 0;

}