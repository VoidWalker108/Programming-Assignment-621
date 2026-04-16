

#include "Customer.h"
#include <cstdlib>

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