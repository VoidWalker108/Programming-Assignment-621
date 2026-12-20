

#ifndef DATAMANAGER_H
#define DATAMANAGER_H
#include <string>
#include <vector>
#include "Account.h"
#include "Transaction.h"
#include "Branch.h"
#include "Teller.h"

using namespace std;

class DataManager { //This directs the code where to save and load the files from while reducing errirs.
    public:
    static void saveCustomers (const vector<Account*>& customers, const string& filename = "../data/customers.dat");
    static vector<Account*> loadCustomers (const string& filename = "../data/customers.dat");

    static void saveTransactions(const vector <Transaction>& transactions, const string& filename = "../data/transactions.dat");
    static vector <Transaction> loadTransactions (const string& filename = "../data/transactions.dat");

    static void saveBranches (const vector<Branch>& branches, const string& filename="../data/branches.dat");
    static vector<Branch> loadBranches(const string& filename = "../data/branches.dat");

    static void saveTellers (const vector<Teller> & tellers, const string& filename = "../data/teller.dat");
    static vector<Teller> loadTellers(const string& filename = "../data/teller.dat");




};


#endif


