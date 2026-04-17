

#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <string>
using namespace std;

struct Transaction {
   
    string accountNumber;
    string accType;
    double amount;
    string date;

    string description;
};
#endif