

#include "Teller.h"
 
    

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
