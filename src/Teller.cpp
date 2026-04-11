

#include "Teller.h"
#include "Customer.h"
#include "Account.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
string encrypt(const string &input) {
    string encrypted = input;
    for (char c : input) encrypted.push_back(c+3);
    return encrypted;
}

Teller::Teller(string id, string name, string password, string branch) {
    tellerID = id;
    fullName = name;
    encryptedPassword = encrypt(password);
    branchCode = branch;
}

Credentials::Credentials(string id, string name, string password, string branch)
    : id(id), name(name), password(password), branch(branch) {}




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
    std::string id, uname, password, branch;
    std::cout << "Enter Teller ID: ";
    std::cin >> id;
    std::cout << "Enter Username: ";
    std::cin>> uname;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');//Co-pilot assistance was used here as password input was being skipped.
    std::cout << "Enter Password: ";
    std::cin >> password; //A "Whitespace error" was occuring here which prevented user input for password by skipping cin>> password.
    std::cout << "Enter Branch code: ";
    std::cin >> branch;

    string encrypedPass = encryptDecrypt(password);
    

    strncpy(u.username, uname.c_str(), sizeof(u.username));
    strncpy(u.password, encrypedPass.c_str(), sizeof(u.password));

    std::ofstream outFile("teller.dat", std::ios::binary);
    outFile.write(reinterpret_cast<char*>(&u), sizeof(u));
    outFile.close();

    std::cout << "Teller credentials saved successfully." << endl;
    return 0;
}//Dat file creation and XOR encryption [end]

int Credentials::Read() { //decrypting and reading from dat file
    User u;
    std::ifstream inFile("teller.dat", std::ios::binary);
    if (inFile.is_open()) {
        inFile.read(reinterpret_cast<char*>(&u), sizeof(u));
        inFile.close();

        std::string decryptedPass = encryptDecrypt(std::string(u.password));
        std::cout << "Login Username: " << u.username << std::endl;
        std::cout << "Login Password: " << decryptedPass << std::endl;
    }
     else {
        
        std::cerr << "Unable to open teller.dat file." << std::endl;
    }
    return 0;
}

 //Demo teller list
 
 
 std::vector<Credentials> Credentials::ReadAll() {
     std::vector<Credentials> creds;
     std::ifstream inFile("tellers.dat", std::ios::binary);
     if (inFile.is_open()) {
         std::string id, name, password, branch;
         while (getline(inFile, id, ',') && getline(inFile, name, ',')
          && getline(inFile, password, ',') && getline(inFile, branch)) {
             creds.push_back(Credentials(id, name, password, branch));
         }
         inFile.close();
     } else {
         std::cerr << "Unable to open teller file teller.cpp line 105." << endl;
     }
     return creds;
    
}



bool Teller::authenticate(string id, string password) {
    return (id == tellerID && encrypt(password) == encryptedPassword);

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


