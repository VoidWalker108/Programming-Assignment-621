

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


         //Logged in (Teller) with teller menu access.
         bool authenticated = false;
    for (auto &t : tellers) {
        for (auto &b : branches) {
            if (t.authenticate (id, pass)) {
                authenticated = true;
                cout << "Welcome, " << t.getName() << "!" << endl;
                cout << "Branch: " << b.getBranchName() << endl;
                cout << "\n--- Teller Menu ---\n";
                cout << "1. Create Account\n";
                cout << "2. View Customer Details\n";
                cout << "3. Process Transactions\n";
                cout << "4. Generate Reports\n";
                cout << "Enter choice (1-4): ";

                cin >> number;
                
                //Account creation 
                if (number == 1) {
                    cout << "\nAccount creation selected.\n" << endl;
                    cout << "Enter account type (Savings, FixedDeposit, Student, Cheque): ";
                    string accType;
                    cin >> accType;

                    

                }
                 else if (number == 2) {
                    cout << "\nView customer details selected.\n" << endl;
                    // Implement customer details viewing logic here
                }
                 else if (number == 3) {
                    cout << "\nProcess transactions selected.\n" << endl;
                    // Implement transaction processing logic here
                }
                 else if (number == 4) {
                    cout << "\nGenerate reports selected.\n" << endl;
                    // Implement report generation logic here
                }
                 else {
                    cout << "\nInvalid choice!\n" << endl;
                }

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