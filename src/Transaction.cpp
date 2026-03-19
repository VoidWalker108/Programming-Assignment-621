

#include "Transaction.h"
#include <iostream>
#include <ctime>
using namespace std;

Transaction::Transaction (string acc, string t, double amt) {
    accountNumber = acc;
    type = t;
    amount = amt;
    time_t now = time(0);
    date = ctime(&now);

}

void Transaction::display() {
    cout << "Transaction: " << type << " | Amount: " << amount
        << " | Date: " << date << endl;
        
}