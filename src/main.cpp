

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <direct.h>
#include "Teller.h"
#include "SavingsAccount.h"
#include "FixedDepositAccount.h"
#include "StudentAccount.h"
#include "ChequeAccount.h"
#include "Branch.h"
#include "Transaction.h"
#include "DataManager.h"
#include "Reports.h"
#include "Utils.h"
#include "Account.h"
using namespace std;
using std::cout; //Was getting a "cout is ambiguous error", hence this fix.




vector<Account*> customers;
vector<Branch> branches;
vector<Teller> tellers;
vector<Transaction> transactions;
Teller* currentTeller = nullptr;
Account* currentCustomer = nullptr;


void loadData() {
    customers = DataManager::loadCustomers();
    branches = DataManager::loadBranches();
    tellers = DataManager::loadTellers();
    transactions = DataManager::loadTransactions();
}


void saveData() {
    DataManager::saveCustomers(customers);
    DataManager::saveBranches(branches);
    DataManager::saveTellers(tellers);
    DataManager::saveTransactions(transactions);
}


void tellerLogin() { //Decrypt from teller.dat and run here
    

    
    string user, password; //Also need a while loop to parse through teller.dat
    cout << "Username: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
    getline(cin, user);
    cout << "Password: ";
    getline(cin, password);

    for (auto& t : tellers) {
        if (t.getUsername() == user && t.authenticate(password)) {
            currentTeller = &t;
            cout << "Login Successful. " << endl;
            cout << "Welcome " << user << "!" << endl;
            return;
        }
    } 
    cout << "login Failed." << endl;
}


void customerLogin() {
    string accNum, pin;
    cout << "Account Number: ";
    cin >> accNum;
    cout << "PIN: ";
    cin >> pin;
    for (auto* acc : customers) {
        if (acc->getAccountNumber() == accNum && acc->verifyPin(pin)) {
            currentCustomer = acc;
            cout << "Login successful." << endl;
            return;
        }
    }
    cout << "Login failed." << endl;
}




void registerCustomer() {
    if (!currentTeller) {
        cout << "Teller not logged in." << endl;
        return;
    }

    string fname, sname, id, contact, email, addr, dob, accType;
    double initDep, bal;

    cout << "First Name: ";
    cin >> fname;
    cout << "Surname: ";
    cin >> sname;
    cout << "ID Number: ";
    cin >> id;


    if (!validateID(id)) {
        cout << "Invalid ID." << endl;
        return;
    }

    cout << "Contact Number: ";
    cin >> contact;
    if (!validateContact(contact)) {
    cout << "Invalid contact." << endl;
        return;
    }


    cout << "Email: ";
    cin >> email;
    if (!validateEmail(email)) {
        cout << "Invalid email." << endl;
        return;
    }

cout << "Address: ";
    cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
    getline(cin, addr);

    cout << "Date of Birth (DD/MM/YYYY): ";
    cin >> dob;
    if (!validateDOB(dob)) {
        cout << "Invalid DOB." << endl;
        return;
    }


    cout << "Account Type (Savings/Cheque/Fixed Deposit/Student): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
    getline(cin, accType);
    if (accType != "Savings" && accType != "Cheque" && accType != "Fixed Deposit" && accType != "Student") {
        cout << "Invalid type." << endl;
        return;
    }



    cout << "Initial Deposit: ";
    cin >> initDep;
    if (initDep < 0) {
        cout << "Invalid amount." << endl;
        return;
    }

    bal = initDep; // Set balance to initial deposit

    string branch = currentTeller->getBranchCode();
    string accNum = generateAccountNumber(accType, branch);
    string pin = generatePin();

    Account* acc = nullptr;


    if (accType == "Savings") {
        acc = new SavingsAccount(accNum, fname, sname, id, contact, email, addr, dob, initDep, branch, pin);
    } 
    else if (accType == "Cheque") {
        acc = new ChequeAccount(accNum, fname, sname, id, contact, email, addr, dob, accType, initDep, branch, pin, bal);
    } 
    
    else if (accType == "Fixed Deposit") {
        acc = new FixedDepositAccount(accNum, fname, sname, id, contact, email, addr, dob, accType, initDep, branch, pin, bal);
    } 
     else if (accType == "Student") {
        acc = new StudentAccount(accNum, fname, sname, id, contact, email, addr, dob, initDep, branch, pin);
    }


    customers.push_back(acc);
    cout << "Account created. Account Number: " << accNum << ", PIN: " << pin << endl;
}

    
void viewCustomerDetails() {
    if (!currentTeller) return;
    string accNum;
    cout << "Account Number: ";
    cin >> accNum;
    for (auto* acc : customers) {
        if (acc -> getAccountNumber() == accNum ) {
            cout << "Name: " << acc-> getFullName() << endl;
            cout << "Balance: " << acc-> getBalance() <<endl ;
            cout << "Type:" << acc->getAccountType() << endl;
            return;
        }
    }
    cout << "Account not found." <<endl;
}
        

void processTransaction() {

    if (!currentTeller) return;
    string accNum, accType;
    double amount;

    cout << "Account Number: ";
    cin >> accNum;
    cout << "Transaction Type (Deposit/Withdrawal): ";
    cin >> accType;
    cout << "Amount: ";
    cin >> amount;

    for (auto* acc : customers) {
        if (acc->getAccountNumber() == accNum) {
             string pin;
            cout << "Customer PIN: ";
            cin >> pin;
            if (!acc->verifyPin(pin)) {
                cout << "Invalid PIN." << endl;
                return;
            }


            try {
                if (accType == "Deposit") {
                    acc->deposit(amount);
                    transactions.push_back({ "Cash Deposit", amount, accNum, "Today", "Teller assisted" });
                } 

                else if (accType == "Withdrawal") {
                    acc->withdraw(amount);
                    transactions.push_back({ "Cash Withdrawal", amount, accNum, "Today", "Teller assisted" });

                }
                cout << "Transaction successful." << endl;

            } 
            catch (const runtime_error& e) {
                cout << e.what() << endl;

            }
            return;
        }
    }
        cout << "Account not found." << endl;
}


void generateReports() {
    if (!currentTeller) return; 

    Reports::generateDailyTransactionReport(transactions);
    Reports::generateCustomerAccountSummary(customers);
    Reports::generateBranchPerformanceReport(branches, customers, transactions);
 }

void viewBalance() { 

    if (!currentCustomer) return;
    cout << "Balance: " << currentCustomer->getBalance() << endl;
}



void performTransaction() {
    if (!currentCustomer) return;
    string accType;
    double amount;

    cout << "Transaction Type (Deposit / Withdrawal / Transfer): ";
    cin >> accType;
    cout << "Amount: ";
    cin >> amount;

    try {

        if (accType == "Deposit") {
            currentCustomer->deposit( amount);
            transactions.push_back({ "Deposit", amount, currentCustomer-> getAccountNumber(), "Today", "Self service" });

        } 
        else if (accType == "Withdrawal") {
            currentCustomer->withdraw(amount) ;
            transactions.push_back ({ "Withdrawal", amount, currentCustomer->getAccountNumber(), "Today", "Self service" }) ;

        }
         else if (accType == "Transfer") { 

            string toAcc;
            cout << "To Account: ";
            cin >> toAcc;
              
            for (auto* acc : customers)  {

                if (acc->getAccountNumber() == toAcc) {

                    currentCustomer->withdraw( amount);
                    acc->deposit(amount);

                    transactions.push_back({ "Transfer", amount, currentCustomer->getAccountNumber(), "Today", "To " + toAcc });
                    cout << "Transfer successful." << endl;
                    return;
                }
            }
            std::cout << "Account not found." << std::endl; 

        }

    } 
    catch (const std::runtime_error& e) {
        std::cout << e.what() << std::endl;

    }
}


void viewStatement() {
    if (!currentCustomer) return;

    cout << "Account Statement" << endl;

    for (const auto& t : transactions) {
        if (t.accountNumber == currentCustomer->getAccountNumber()) {
            cout << t.type << " " << t.amount << " " << t.date << endl;


        }
    }
}


  void changePin() {
    if  (!currentCustomer) return;
    string oldPin, newPin;

    cout << "Old PIN: ";
    cin >> oldPin;

    if (!currentCustomer-> verifyPin(oldPin)) {
        cout << "Invalid PIN." << endl;
        return;

    }

    cout << "New PIN: ";
    cin >> newPin;

    if  (newPin.length() != 5 || !std::all_of(newPin.begin(), newPin.end(), ::isdigit)) {
        cout << "Invalid PIN." << endl;
        return;
    }


    currentCustomer->setPin(newPin);
    std::cout << "PIN changed." << std::endl;
}

//Int Main Begins ***
int main() {
    _mkdir("data");
    loadData();

    if (branches.empty()) {
        branches.push_back({"B001", "Durban Branch", "Durban Central"}); //Its not encrypted, but its not sensitive info either. So I am leaving it as is for testing purposes.
        branches.push_back({"B002", "Baker Street Branch", "London"});
        branches.push_back({"B003", "Head Office", "Western Cape"});
    }

    int choice;
    while(true) {
    
    

    cout << "=== Multi-Branch Banking Management System ===" << endl;
    cout << "1. Select Teller Login\n";
    cout << "2. Select Customer Login\n";
    cout << "3. Exit\n";
    

    cout << "Enter choice (1 or 2): ";
    cin >> choice;

    if (choice == 0) {
        Credentials credentials;
        credentials.Creat();
        return 0;
    }
   
    
    else if (choice == 1) {  
        tellerLogin();
        if (currentTeller) {
            while (currentTeller) {

        
        cout << "\n--- Teller Menu ---\n";
        cout << "1. Register New Customer\n";
        cout << "2. View Customer Details\n";
        cout << "3. Process Transactions\n";
        cout << "4. Generate Reports\n";
        cout << "5. Logout\n";
        cout << "Enter choice (1-5): ";

        cin >> choice;

        if (choice == 1) registerCustomer(); //This was undefined at first. It gave me a direction on naming functions and how to code it.
        else if (choice == 2) viewCustomerDetails();
        else if (choice == 3) processTransaction();
        else if (choice == 4) generateReports();
        else if (choice == 5) {
            currentTeller= nullptr;
            break;
        }

            }
        }
    }
    else if (choice == 2) {
        customerLogin();
        if(currentCustomer) {
            while(currentCustomer) {
                cout << "Customer Menu\n";
                cout << "1. View Balance\n";
                cout << "2. Perform Transactionss\n";
                cout << "3. View statements\n";
                cout << "4. Change PIN\n";
                cout << "5. Logout\n";
                cin >> choice;

                if (choice == 1) viewBalance();
                else if (choice ==2) performTransaction();
               else  if (choice == 3) viewStatement();
                else if (choice ==4) changePin();
                else if (choice ==5) {
                    currentCustomer =nullptr;
                    break;
                }

            }
        }
           
        }

        else if (choice == 3) break;

    }

    
    saveData();
        for (auto* acc : customers) delete acc;
        return 0;
    }


//Int Main end ***
