

#include "Teller.h"
#include "Customer.h"
#include "Account.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <openssl/sha.h>
#include <string>
#include <cstring>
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

};

//Dat file creation and XOR encryption [start]
std::string Credentials::encryptDecrypt(const std::string& data) {
    char key = 'K';
    std::string output = data;
    for (size_t i=0; i < data.size(); ++i) {
        output[i] = data[i] ^ key;
    }
    return output;
}

struct User {
    char username[50];
    char password[50];

};

int Credentials::Creat() {
    User u;
    string uname, pass;
    std::cout << "Enter username: ";
    std::cin>> uname;
    std::cout << "Enter password: ";
    std::cin >> pass;

    string encrypedPass = encryptDecrypt(pass);
    

    strncpy(u.username, uname.c_str(), sizeof(u.username));
    strncpy(u.password, encrypedPass.c_str(), sizeof(u.password));

    std::ofstream outFile("teller.dat", std::ios::binary);
    outFile.write(reinterpret_cast<char*>(&u), sizeof(u));
    outFile.close();

    std::cout << "Teller credentials saved successfully." << endl;
    return 0;
}//Dat file creation and XOR encryption [end]

//Decrypting and reading from dat file [start]

 int Credentials::Read() {
    User u;
    std::ifstream inFile("teller.dat", std::ios::binary);
    if (inFile.is_open()) {
        inFile.read(reinterpret_cast<char*>(&u), sizeof(u));
        inFile.close();

        string decryptedPass = encryptDecrypt(string(u.password));
        std::cout << "Login Username: " << u.username << endl;
        std::cout << "Login Password: " << decryptedPass << endl;
    } else {
        std::cerr << "Unable to open teller.dat file." << endl;
    }
    return 0;

    std::string decryptPass = encryptDecrypt(std::string(u.password));

    if (uname ==u.username && pass == decryptPass) {
        std::cout << "Authentication successful!" << endl;
    } else {
        std::cout << "Authentication failed!" << endl;
    }
return 0;
}//Decrypting and reading from dat file [end]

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


