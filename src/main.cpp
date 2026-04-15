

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
    vector<Account*> accounts;
    vector<Branch> branches = Branch().getBranches();
    vector<Transaction> transactions;

    cout << "=== Multi-Branch Banking Management System ===" << endl;
    cout << "1. Select Customer\n";
    cout << "2. Select Teller\n";
    int number;

    cout << "Enter choice (1 or 2): ";
    cin >> number;

    if (number == 0) {
        Credentials credentials;
        credentials.Creat();
        return 0;
    }
    else if (number == 1) {  //Need to create a customer file and store details.
        // Customer functionality not implemented yet.
        cout << "Customer functionality is not available yet." << endl;
        return 0;
    }
    else if (number == 2) {
        string tellerId;
        string tellerPassword;
        cout << "Enter Teller ID: ";
        cin >> tellerId;
        cout << "Enter Password: ";
        cin >> tellerPassword;

        Credentials credentials;
        string tellerName;
        string branchCode;
        if (!credentials.verifyLogin(tellerId, tellerPassword, tellerName, branchCode)) {
            cout << "Invalid credentials!" << endl;
            return 0;
        }

        string branchName = "Unknown";
        for (auto &b : branches) {
            if (b.getBranchCode() == branchCode) {
                branchName = b.getBranchName();
                break;
            }
        }

        cout << "Welcome, " << tellerName << "!" << endl;
        cout << "Branch: " << branchName << endl;
        cout << "\n--- Teller Menu ---\n";
        cout << "1. Create Account\n";
        cout << "2. View Customer Details\n";
        cout << "3. Process Transactions\n";
        cout << "4. Generate Reports\n";
        cout << "Enter choice (1-4): ";

        cin >> number;

        if (number == 1) {
            cout << "\nAccount creation selected.\n" << endl;
            cout << "Enter account type (Savings, FixedDeposit, Student, Cheque): ";
            string accType;
            cin >> accType;
        }
        else if (number == 2) {
            cout << "\nView customer details selected.\n" << endl;
        }
        else if (number == 3) {
            cout << "\nProcess transactions selected.\n" << endl;
        }
        else if (number == 4) {
            cout << "\nGenerate reports selected.\n" << endl;
        }
        else {
            cout << "\nInvalid choice!\n" << endl;
        }
    }
    else {
        cout << "Invalid choice!" << endl;
        return 0;
    }

    //Example account registration
   

    //transaction example
    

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