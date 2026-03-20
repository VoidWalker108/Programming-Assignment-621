

#include <iostream>
#include <vector>
#include "Teller.h"
#include "SavingsAccount.h"
#include "FixedDepositAccount.h"
#include "StudentAccount.h"
#include "ChequeAccount.h"
#include "Branch.h"
#include "Transaction.h"
#include "Customer.h"
#include "Account.h"
using namespace std;

int main() {
    vector<Teller> tellers;
    vector<Account*> accounts;
    vector<Branch> branches;
    vector<Transaction> transactions;
    
    //Demo teller(with list in Teller.cpp) and branches
    auto tellerList = Teller().getTellers();
        for (auto &t : tellerList) tellers.push_back(t);

    auto branchList = Branch().getBranches();
        for (auto &b : branchList) branches.push_back(b);

    

    cout << "=== Multi-Branch Banking Management System ===" << endl;
    cout << "1. Select Customer\n";
    cout << "2. Select Teller\n";
    int number;
    
        cout << "Enter choice (1 or 2): ";
        cin >> number;

    if (number == 1) {  //Need to create a customer file and store details.
        cout << "\n--Customer Login--\n" ;
        cout << "Enter Account Number: ";
        cin >> accountNumber;
       
    }
        
        

    //Teller authentication and login
     else if (number == 2) {
         auto tellerList = Teller().getTellers();
        string id, pass;
        cout << "\n--Teller Login--\n" ;
         cout << "Teller ID: ";
         cin >> id;
         cout << "Password: ";
         cin >> pass;

         bool authenticated = false;
    for (auto &t : tellers) {
        for (auto &b : branches) {
            if (t.authenticate (id, pass)) {
                authenticated = true;
                cout << "Welcome, " << t.getName() << "!" << endl;
                cout << "Branch: " << b.getBranchName() << endl;
                break;
            }
        }
    }

    if (!authenticated) {
        cout << "Invalid credentials!" << endl;
        return 0;
    }

    }

    else {
        cout << "Invalid choice!" << endl;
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