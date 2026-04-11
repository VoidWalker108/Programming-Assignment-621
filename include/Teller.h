

#ifndef TELLER_H
#define TELLER_H
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include "Customer.h"
using namespace std;

class Teller {
    private:
    string tellerID;
    string fullName;
    string encryptedPassword;
    string branchCode;
    

    public:
    
    

    Teller(string id="", string name="", string password="", string branch="");
    bool authenticate(string id, string password);
    string getBranchCode();
    string getName();
    std::vector<Teller> getTellers();
    std::vector<Customer> getAccReg();
};

class Credentials {
    public:
    Credentials(string id="", string name="", string password="", string branch="");
    int Creat();
    int Read();
    string encryptDecrypt(const string &input);
    std::vector<Credentials> ReadAll();
    std::string id, name, password, branch;
};

#endif