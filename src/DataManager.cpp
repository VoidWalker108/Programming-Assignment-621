

#include "DataManager.h"
#include <fstream>
#include <iostream>
#include <string>
#include "SavingsAccount.h"
#include "ChequeAccount.h"
#include "FixedDepositAccount.h"
#include "StudentAccount.h"
#include "Utils.h"

#include "Transaction.h"

using namespace std;

#ifndef  _WIN32 //A cool little feature I found that can the code cross-platform compatible.
#include <direct.h> 
//I would have included the other lines to make it cross-platform but was running into errors.
//Its safest for me to run it on the OS it was coded on - Windows.

#endif 

static void ensureDirectoryExists (const string& filename) { //This code is to ensure the directoreis exists.
    size_t pos = filename.find_last_of("/\\"); //This searches both Windows and other OS.
    if (pos == string::npos) return;
    string dir = filename.substr(0, pos);

    #ifndef _WIN32 
    _mkdir(dir.c_str());
    //A conditional statement #else can be added here to make it crossplatform.
    #endif

}

void DataManager::saveCustomers(const vector<Account*> & customers, const string& filename) {
    ensureDirectoryExists(filename);
    ofstream file(filename, std::ios::binary);
    if(!file) {
        cerr<< "Error opening file for writing: "<< filename << endl;
        return;
    }

    size_t size = customers.size();
    file.write (reinterpret_cast <const char*> (&size), sizeof(size_t));
    for (const auto* acc : customers) {
        string accType = acc-> getAccountType();
        size_t len = accType.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof (size_t));
        file.write(accType.c_str(), len);

        string accNum = acc->getAccountNumber();
        len = accNum.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(accNum.c_str(), len);

        string fname = acc-> getFirstName();
        len = fname.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(fname.c_str(), len);

        string sname = acc -> getSurname();
        len = sname.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(sname.c_str(), len);

        string id = acc-> getIDNumber();
        len = id.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(id.c_str(), len);

        string contact = acc-> getContactNumber();
        len = contact.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(contact.c_str(), len);

        string em = acc-> getEmail();
        len = em.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(em.c_str(), len);

        string addr = acc->getAddress();
        len = addr.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(addr.c_str(), len);

        string dob = acc ->getDateOfBirth();
        len = dob.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(dob.c_str(), len);

        double bal = acc-> getBalance();
        file.write(reinterpret_cast<const char*> (&bal), sizeof(double));

        string branch = acc->getBranchCode();
        len = branch.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(branch.c_str(), len);

        string encryptPin = acc-> getEncryptedPin();
        len = encryptPin.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(encryptPin.c_str(), len);
    }

    file.close();
}

vector<Account*> DataManager::loadCustomers(const string& filename) {
    vector <Account*> customers;
    ifstream file (filename, std::ios::binary);
    if(!file)  {
        cerr<< "Warning! File not found: " <<filename<< ". Starting wiht no customers." 
        << endl;
        return customers;
    }
    size_t size = 0;
    file.read(reinterpret_cast<char*> (&size), sizeof(size_t));
    if (!file || size ==0) {
        file.close();
        return customers;

    }

    for (size_t i = 0; i < size; i++) {
string accType, accNum, fname, sname, id, contact, em, dob, addr, branch, encryptPin;
double bal;
size_t len;

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        accType.resize(len);
        file.read(&accType[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        accNum.resize(len);
        file.read(&accNum[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        fname.resize(len);
        file.read(&fname[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        sname.resize(len);
        file.read(&sname[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        id.resize(len);
        file.read(&id[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        contact.resize(len);
        file.read(&contact[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        em.resize(len);
        file.read(&em[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        addr.resize(len);
        file.read(&addr[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        dob.resize(len);
        file.read(&dob[0], len);

        file.read(reinterpret_cast<char*> (&bal), sizeof(double));

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        branch.resize(len);
        file.read(&branch[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        encryptPin.resize(len);
        file.read(&encryptPin[0], len);

        Account* acc = nullptr;
        string pin = decryptPin(encryptPin);

        if (accType == "Savings") {
            acc = new SavingsAccount (accNum, fname, sname, id, contact, em, addr, dob, bal, branch, pin);

        } else if (accType == "Cheque") {
            acc = new ChequeAccount (accNum, fname, sname, id, contact, em, addr, dob, accType, bal, branch, pin, bal);
        }
        else if (accType == "Fixed Deposit") {
            acc = new FixedDepositAccount (accNum, fname, sname, id, contact, em, addr, dob, accType, bal, branch, pin, bal);

         } else if (accType == "Student") {
            acc = new StudentAccount (accNum, fname, sname, id, contact, em, addr, dob, bal, branch, pin);

        }
        if (acc) customers.push_back(acc);
    }
    file.close();
    return customers;
}

    void DataManager::saveTransactions(const vector<Transaction>& transactions, const string& filename) {
        ensureDirectoryExists(filename);
        ofstream file(filename, std::ios::binary);
        if (!file) {
            cerr << "Error opening file for write:" << filename<< endl;
            return;
        }

        size_t size = transactions.size(); //transaction info (type, account number, date, and description.)
        file.write(reinterpret_cast<const char* > (&size), sizeof(size_t));
        for (const auto& t: transactions) {
            size_t len =t.type.length();
            file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
            file.write(t.type.c_str(), len);

            file.write(reinterpret_cast<const char*> (&t.amount), sizeof(double));
             len = t.accountNumber.length();
             file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
             file.write(t.accountNumber.c_str(), len);

            len= t.date.length();
            file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
            file.write(t.date.c_str(), len);

            len = t.description.length();
             file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
            file.write(t.description.c_str(), len);
        }
        file.close();
    }


    vector<Transaction> DataManager::loadTransactions( const string& filename) { //For performing and saving transactions.
        vector<Transaction> transactions;
        ifstream file(filename, std::ios::binary);
        if (!file) {
            cerr<< "Warning, file not found! :" <<filename << ". starting with no transactions." << endl;
            return transactions;
        }

        size_t size =0;
        file.read (reinterpret_cast< char*> (&size), sizeof(size_t));
        if (!file || size==0) {
            file.close();
            return transactions;
        }

        for (size_t i= 0; i <size; i++) {
            Transaction t;
            size_t len;
            file.read(reinterpret_cast <char*> (&len), sizeof(size_t));
            t.type.resize(len);
            file.read(&t.type[0], len);

            file.read(reinterpret_cast <char*> (&t.amount), sizeof(double));
            file.read(reinterpret_cast <char*> (&len), sizeof(size_t));
            t.accountNumber.resize(len);
            file.read(&t.accountNumber[0], len);

            file.read(reinterpret_cast <char*> (&len), sizeof(size_t));
            t.date.resize(len);
            file.read(&t.date[0], len);

             file.read(reinterpret_cast <char*> (&len), sizeof(size_t));
            t.description.resize(len);
            file.read(&t.description[0], len);

            transactions.push_back(t);


            

        }
        file.close();

        return transactions;
    }


    void DataManager::saveBranches(const vector<Branch>& branches, const string& filename)  {
        ensureDirectoryExists(filename);
        ofstream file(filename, std::ios::binary);
        if(!file) {
            cerr << "Error opening file for writing: " << filename<< endl; //For saving branches.
            return;
        }

        


        size_t size =branches.size();
        file.write(reinterpret_cast<const char*>(&size), sizeof(size_t));
        for (const auto& b: branches)  {

            size_t len= b.code.length();
            file.write(reinterpret_cast <const char*> (&len), sizeof(size_t));
            file.write(b.code.c_str(), len);

          

            len= b.name.length();
            file.write(reinterpret_cast <const char*> (&len), sizeof(size_t));
            file.write(b.name.c_str(), len);



            len= b.location.length();
            file.write(reinterpret_cast <const char*> (&len), sizeof(size_t));
            file.write(b.location.c_str(), len);

           
           

        }
        

        file.close();
    }


    vector<Branch> DataManager::loadBranches(const string& filename) {
        vector<Branch> branches;
        ifstream file(filename, std::ios::binary);
        if (!file) {
            cerr << "Warning, file not found: " <<filename << ".Starting with no branches." << endl; //This is for testing purposes to see whether it will run.
        } //Note: Remove "starting with no branches" submission**

        size_t size=0;
        file.read(reinterpret_cast<char*> (&size), sizeof(size_t));
        if (!file || size ==0) {
            file.close();
            return branches;
        }

        for (size_t i=0; i < size; i++) {
            Branch b;
            size_t len;
            file.read(reinterpret_cast< char*> (&len), sizeof(size_t));
            b.code.resize(len);
            file.read(&b.code[0], len);

            file.read(reinterpret_cast <char*> (&len), sizeof(size_t));
            b.name.resize(len);
            file.read(&b.name[0], len);

            file.read(reinterpret_cast<char*> (&len), sizeof(size_t));
            b.location.resize(len);
            file.read(&b.location[0], len);
            branches.push_back(b);

        }
        file.close();
        return branches;

    } 

    void DataManager::saveTellers(const vector<Teller>& tellers, const string& filename)  {
        ensureDirectoryExists(filename);
        ofstream file(filename, std::ios::binary);
        if (!file) {
            cerr << "Error opening file: " << filename<< endl;
            return;
        }

        size_t size= tellers.size();
        file.write(reinterpret_cast <const char*> (&size), sizeof(size_t));
        for (const auto& t : tellers) {
            size_t len = t.getUsername().length();
            file.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        file.write(t.getUsername().c_str(), len);

        len = t.getEncryptedPassword().length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        file.write(t.getEncryptedPassword().c_str(), len);

         len = t.getBranchCode().length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        file.write(t.getBranchCode().c_str(), len);

         int attempts = t.getLoginAttempts();
        file.write(reinterpret_cast<const char*>(&attempts), sizeof(int));

        }
        file.close();
    }


 vector<Teller> DataManager::loadTellers(const string& filename) {
    vector<Teller> tellers;
    ifstream file(filename, std::ios::binary);
    if (!file) {
         cerr << "Warning: file not found: " << filename << ". Starting with no tellers." << endl;
        return tellers;
    }
    size_t size = 0;
    file.read(reinterpret_cast<char*>(&size), sizeof(size_t));
    if (!file || size == 0) {
        file.close();
        return tellers;
    }
    for (size_t i = 0; i < size; i++) {
        string user, pass, branch;
        int attempts;
        size_t len;
        file.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        user.resize(len);
        file.read(&user[0], len);

         file.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        pass.resize(len);
        file.read(&pass[0], len);

         file.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        branch.resize(len);
        file.read(&branch[0], len);

        file.read(reinterpret_cast<char*>(&attempts), sizeof(int));
        Teller t(user, decryptPin(pass), branch);
        //How to add lockout??
        tellers.push_back(t);
    }
    file.close();
    return tellers;
}