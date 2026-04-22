

#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <vector>
#include <string>
using namespace std;

class Customer { //Customer creation  
    private:
    string accountNumber;
    string fullName;
    int idNumber;
    int contactNumber;
    string email;
    string address;
    int dateOfBirth;
    string accountType;
    string branchCode;
    int pin;

    public:

    Customer(string accountNum="", string name="", int id=0, int contact=0, 
        string mail="", string addr="", int dob=0, string accType="", 
        string branch="", int p=0);
    bool authenticate(string accountNumber, int pin);
    string getContactInfo();
    string getName();
    
    std::vector<Customer> getCustomers();
};

class CCredentials {
    public:
    CCredentials(string id="", string fullName="", int pin=0, string branch="");
    int Create();
    int CRead();
    std::string encryptDecrypt(const std::string &input);
    bool verifyLogin(const std::string &idNumber,  std::string &outName, const int &pin, std::string &outBranchCode);
    std::vector<CCredentials> ReadAll();
    std::string id, name, pin, branch;
};




#endif