

#include "DataManager.h"
#include <fstream>
#include <iostream>
#include <string>
#include "SavingsAccount.h"
#include "ChequeAccount.h"
#include "FixedDepositAccount.h"
#include "StudentAccount.h"
#include "Utils.h"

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
       size_t len = accNum.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(accNum.c_str(), len);

        string fname = acc-> getFirstName();
        size_t len = fname.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(fname.c_str(), len);

        string sname = acc -> getSurname();
         size_t len = sname.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(sname.c_str(), len);

        string id = acc-> getIDNumber();
        size_t len = id.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(id.c_str(), len);

        string contact = acc-> getContactNumber();
       size_t  len = contact.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(contact.c_str(), len);

        string em = acc-> getEmail();
        size_t len = em.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(em.c_str(), len);

        string addr = acc->getAddress();
        size_t len = addr.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(addr.c_str(), len);

        string dob = acc ->getDateOfBirth();
        size_t len = dob.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(dob.c_str(), len);

        double bal = acc-> getBalance();
        file.write(reinterpret_cast<const char*> (&bal), sizeof(double));

        string branch = acc->getBranchCode();
        size_t len = branch.length();
        file.write(reinterpret_cast<const char*> (&len), sizeof(size_t));
        file.write(branch.c_str(), len);

        string encryptPin = acc-> getEncryptedPin();
        size_t len = encryptPin.length();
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

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        branch.resize(len);
        file.read(&branch[0], len);

        file.read(reinterpret_cast<char*> (&len), sizeof (size_t));
        encryptPin.resize(len);
        file.read(&encryptPin[0], len);

        file.read(reinterpret_cast<char*> (&bal), sizeof(double));

        Account* acc = nullptr;
        string pin = decryptPin(encryptPin);

        if (accType == "Savings") {
            acc = new SavingsAccount (accNum, fname, sname, id, contact, em, addr, dob, bal, branch, pin);

        } else if (accType == "Cheque") {
            acc = new ChequeAccount (accNum, fname, sname, id, contact, em, addr, dob, bal, branch, pin);
        }
        else if (accType == "Fixed Deposit") {
            acc = new FixedDepositAccount (accNum, fname, sname, id, contact, em, addr, dob, bal, branch, pin);

         }else if (accType == "Student") {
            acc = new StudentAccount (accNum, fname, sname, id, contact, em, addr, dob, bal, branch, pin);

        }
        if (acc) customers.push_back(acc);

        file.close();
        return customers;
    } //line 154