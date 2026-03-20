

#include "Teller.h"
#include "Customer.h"
#include "Account.h"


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
vector<Teller> Teller::getTellers() {
    vector<Teller> tellers;
    Teller t1("T001", "John Doe", "pass123", "BR001");
        tellers.push_back(t1);
    Teller t2("T002", "Jane Smith", "pass456", "BR002");
        tellers.push_back(t2);
    Teller t3("T003", "Emily Davis", "pass789", "BR003");
        tellers.push_back(t3);
    return tellers;
};
    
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
    
    // Generate a new account number (adjust accType as needed)
    string accNum = accNumGen("Savings", "");  // Call free function from Account.cpp
    
    // Extract part if needed (optional)
    string extractedNum = getNumGen(accNum);
    
    // Create Customer with proper args (based on Customer.h members)
    // Assuming you have/get the required values; replace placeholders
    Customer newCust(accNum, "Full Name", 12345, 987654321, "email@example.com", "Address", 19900101, "Savings", "BR001", 1234);
    accReg.push_back(newCust);
    
    return accReg;
}


