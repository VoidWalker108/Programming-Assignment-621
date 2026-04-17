

#ifndef TELLER_H
#define TELLER_H
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include "Customer.h"
//I had "using namespace as std", howwever it gave errors, hence I used std::

class Teller {
    private:
    std::string tellerID;
    std::string fullName;
    std::string encryptedPassword;
    std::string branchCode;
    std::string username;
    int loginAttempts;
    

    public:
    
    

    Teller(std::string user= "", std::string id="", std::string name="", std::string password="", std::string branch="");
    bool authenticate(std::string id, std::string password);

    std::string getUsername() const {
        return username;
    }
    std::string getBranchCode() const {
        return branchCode;
    }
    std::string getEncryptedPassword() const { return encryptedPassword;}

    int getLoginAttempts() const {
        return loginAttempts;
    }

    bool authenticate(std::string pass);

    void resetAttempts() {
        loginAttempts= 0;
    }

    void incrementAttempts() {
        loginAttempts++; }

        bool islocked() {
            return loginAttempts >=3;
        }
    }
   ;
    
    std::vector<Teller> getTellers();
    std::vector<Customer> getAccReg();


class Credentials {
    public:
    Credentials(string id="", string name="", string password="", string branch="");
    int Creat();
    int Read();
    std::string encryptDecrypt(const std::string &input);
    bool verifyLogin(const std::string &tellerId, const std::string &password, std::string &outName, std::string &outBranchCode);
    std::vector<Credentials> ReadAll();
    std::string id, name, password, branch;
};

#endif