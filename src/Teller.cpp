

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

bool Teller::authenticate(string id, string pass) {
    return (id == tellerID && encrypt(pass) == encryptedPassword);

}

string Teller::getBranchCode() {
    return branchCode;
}
string Teller::getName(){
    return fullName;
}
