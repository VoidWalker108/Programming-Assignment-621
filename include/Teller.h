

#ifndef TELLER_H
#define TELLER_H
#include <string>
#include <vector>
#include "Customer.h"
using namespace std;

class Teller {
    private:
    string tellerID;
    string fullName;
    string encryptedPassword;
    string branchCode;
    

    public:
    
    

    Teller(string id="", string name="", string pass="", string branch="");
    bool authenticate(string id, string pass);
    string getBranchCode();
    string getName();
    
    std::vector<Teller> getTellers();
    std::vector<Customer> getAccReg();
   

};

class Credentials {
    public:

    int Creat();
    
    string encryptDecrypt(const string &input);
    string uname, pass;

    int Read();
};



#endif