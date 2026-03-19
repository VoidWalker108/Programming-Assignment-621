

#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <string>
using namespace std;

class Transaction {
    private:
    string accountNumber;
    string type;
    double amount;
    string date;

    public:
    Transaction(string acc, string t, double amt);
    void display();

};
#endif