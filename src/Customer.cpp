

#include "Customer.h"
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>


Customer::Customer(string accountNum, string name, int id, int contact, //Customer creation
    string mail, string addr, int dob, string accType, string branch, int p) {
    accountNumber = accountNum;
    fullName = name;
    idNumber = id;
    contactNumber = contact;
    email = mail;
    address = addr;
    dateOfBirth = dob;
    accountType = accType;
    branchCode = branch;
    pin = p;

}

vector<Customer> Customer::getCustomers() {
    vector<Customer> customers;
    Customer c1("ACC-BR001-10001", "Alice Smith", 12345, 1234567890,
         "alice.smith@email.com", "123 Main St", 1990, "Savings",
          "BR001", 1234);
    customers.push_back(c1);
    return customers;
}

static std::string getCustomerDataPath() {
    {
        std::ifstream test("customer.dat", std::ios::binary);
        if (test.is_open()) {
            return "customer.dat";
        }
    }
    {
        std::ifstream test("src/customer.dat", std::ios::binary);
        if (test.is_open()) {
            return "src/customer.dat";
        }
    }
    {
        std::ifstream test("../customer.dat", std::ios::binary);
        if (test.is_open()) {
            return "../customer.dat";
        }
    }
    return "customer.dat";
}

struct CUserRecord {
    char customerId[20];
    char fullName[50];
    char pin[10];
    char branchCode[20];
};

CCredentials::CCredentials(string id, string fullName, int pin, string branch)
    : id(id), name(fullName), pin(std::to_string(pin)), branch(branch) {}

int CCredentials::Create() {
    CUserRecord u;
    std::string custId;
    std::string fullNameInput;
    std::string pinInput;
    std::string branchInput;

    std::cout << "Enter Customer ID: ";
    std::cin >> custId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter Full Name: ";
    std::getline(std::cin, fullNameInput);
    std::cout << "Enter PIN: ";
    std::cin >> pinInput;
    std::cout << "Enter Branch Code: ";
    std::cin >> branchInput;

    std::string encryptedPin = encryptDecrypt(pinInput);

    std::strncpy(u.customerId, custId.c_str(), sizeof(u.customerId) - 1);
    u.customerId[sizeof(u.customerId) - 1] = '\0';
    std::strncpy(u.fullName, fullNameInput.c_str(), sizeof(u.fullName) - 1);
    u.fullName[sizeof(u.fullName) - 1] = '\0';
    std::strncpy(u.pin, encryptedPin.c_str(), sizeof(u.pin) - 1);
    u.pin[sizeof(u.pin) - 1] = '\0';
    std::strncpy(u.branchCode, branchInput.c_str(), sizeof(u.branchCode) - 1);
    u.branchCode[sizeof(u.branchCode) - 1] = '\0';

    std::string filePath = getCustomerDataPath();
    std::ofstream outFile(filePath, std::ios::binary | std::ios::app);
    if (!outFile.is_open()) {
        std::cerr << "Unable to open " << filePath << " for writing." << std::endl;
        return -1;
    }

    outFile.write(reinterpret_cast<char*>(&u), sizeof(u));
    outFile.close();
    std::cout << "Customer credentials saved successfully." << std::endl;
    return 0;
}

int CCredentials::CRead() { //decrypting and reading from dat file
    CUserRecord u;
    std::string filePath = getCustomerDataPath();
    std::ifstream inFile(filePath, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Unable to open customer.dat file." << std::endl;
        return -1;
    }

    bool anyRecord = false;
    while (inFile.read(reinterpret_cast<char*>(&u), sizeof(u))) {
        anyRecord = true;
        std::string decryptedPin = encryptDecrypt(std::string(u.pin));
        std::cout << "Customer ID: " << u.customerId << std::endl;
        std::cout << "Full Name: " << u.fullName << std::endl;
        std::cout << "PIN: " << decryptedPin << std::endl;
        std::cout << "Branch: " << u.branchCode << std::endl;
        std::cout << "---------------------------" << std::endl;
    }

    if (!anyRecord) {
        std::cout << "No customer records found in " << filePath << "." << std::endl;
    }

    inFile.close();
    return 0;
}

bool CCredentials::verifyLogin(const std::string &idNumber, std::string &outName, const int &pin, std::string &outBranchCode) {
    CUserRecord u;
    std::string filePath = getCustomerDataPath();
    std::ifstream inFile(filePath, std::ios::binary);
    if (!inFile.is_open()) {
        return false;
    }

    std::string pinString = std::to_string(pin);
    while (inFile.read(reinterpret_cast<char*>(&u), sizeof(u))) {
        std::string storedId(u.customerId);
        std::string storedPin(encryptDecrypt(std::string(u.pin)));
        if (idNumber == storedId && pinString == storedPin) {
            outName = std::string(u.fullName);
            outBranchCode = std::string(u.branchCode);
            return true;
        }
    }

    return false;
}

std::vector<CCredentials> CCredentials::ReadAll() {
    std::vector<CCredentials> creds;
    CUserRecord u;
    std::string filePath = getCustomerDataPath();
    std::ifstream inFile(filePath, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Unable to open " << filePath << " for reading." << std::endl;
        return creds;
    }

    while (inFile.read(reinterpret_cast<char*>(&u), sizeof(u))) {
        std::string decryptedPin = encryptDecrypt(std::string(u.pin));
        int pinValue = 0;
        try {
            pinValue = std::stoi(decryptedPin);
        } catch (...) {
            pinValue = 0;
        }
        creds.emplace_back(std::string(u.customerId), std::string(u.fullName), pinValue, std::string(u.branchCode));
    }

    inFile.close();
    return creds;
}

std::string CCredentials::encryptDecrypt(const std::string& data) {
    char key = 'K';
    std::string output = data;
    for (size_t i = 0; i < data.size(); ++i) {
        output[i] = data[i] ^ key;
    }
    return output;
}
