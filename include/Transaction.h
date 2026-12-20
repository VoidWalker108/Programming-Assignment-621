

#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <string>
using namespace std;

struct Transaction {
   
    string type;

    double amount;
    string accountNumber;
    string date;
    string description;

    
};


#endif