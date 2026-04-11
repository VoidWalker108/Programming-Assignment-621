

#include "Teller.h"
#include "Customer.h"
#include "Account.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <openssl/sha.h>

string encrypt(const string &input) {
    string encrypted = input;
    for (char c : input) encrypted.push_back(c+3);
    return encrypted;
}

Teller::Teller(string id, string name, string pass, string branch) {
    tellerID = id;
    fullName = name;
    encryptedPassword = encrypt(pass);
    branchCode = branch;

}
 //Demo teller list
 std::vector<Teller> Teller::getTellers(){
    std::vector<Teller> tellers;
    ifstream tellerFile("tellers.txt");
    if (tellerFile.is_open()) {
        string id, name, pass, branch;
        while (getline(tellerFile, id, ',') && getline(tellerFile, name, ',')
         && getline(tellerFile, pass, ',') && getline(tellerFile, branch)) {
            tellers.push_back(Teller(id, name, pass, branch));
        }
        tellerFile.close();
    } else {
        cerr << "Unable to open teller file." << endl;
    }
    return tellers;
}
bool Teller::authenticate(string id, string pass) {
    return (id == tellerID && encrypt(pass) == encryptedPassword);

}

string Teller::getBranchCode() {
    return branchCode;
}
string Teller::getName(){
    return fullName;
}

    vector<Customer> Teller::getAccReg() {
    vector<Customer> accReg;
    
    // Generate a new account number
    string accountNumber = Account::generateAccountNumber();
    
    // Create Customer with proper args (based on Customer.h members)
    // Assuming you have/get the required values; replace placeholders
    Customer newCust(accountNumber, "Full Name", 12345, 987654321, "email@example.com", "Address", 19900101, "Savings", "BR001", 1234);
    accReg.push_back(newCust);
    
    return accReg;
}


