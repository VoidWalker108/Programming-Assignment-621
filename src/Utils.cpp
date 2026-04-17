

#include "Utils.h"
#include <string>
#include <cctype>
#include < cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

string encryptPin(string pin ) {
    string encrypted;
    for (char c : pin) {
        encrypted += c + 3; //Ceaser shift encryption
    }
    return encrypted;
}

string decryptPin (string encrypted) {
    string decrypted;
    for (char c : encrypted) {
        decrypted += c - 3;

    }
    return decrypted;

}

bool validateID( string id) {
    if (id.length() != 13) return false;
    for (char c : id) {
        if (!isdigit(c)) return false;
    }
    return true;
}

bool validateContact(string  contact) {
    if (contact.length() != 10) return false;
    for (char c : contact) {
        if (!isdigit(c)) return false;

    }
    return true;
}


bool validateEmail( string email) {
    size_t atposition = email.find('@');
    if (atposition == string::npos) return false;
    
    size_t dotpos = email.find('.', atposition);
    if(dotpos == string::npos) return false;
    return true;
}

bool validateDOB( string dob ) {
    if (dob.length()  != 10 ) return false;
    if (dob[2] != '/' || dob[5] != '/') return false;

    string dd = dob.substr(0, 2);
    string mm = dob.substr(3, 2);
    string yyyy  = dob.substr(6, 4);

    if (!isdigit(dd[0]) || !isdigit(dd[1])) return false;
    if (!isdigit(mm[0]) || !isdigit(mm[1])) return false;


    for  (char c : yyyy) if (!isdigit(c)) return false;

    int day = stoi(dd) ;  
    int month = stoi(mm);
    int year = stoi(yyyy);

    if (day < 1 || day > 31 ||  month < 1 || month > 12 ||year < 1900 || year > 2026 ) return false;

    return true;
}


string generateAccountNumber(string accType, string branch) {
    string num = accType + "-" + branch + "-" ;
    srand(time(0));
    for (int i =0 ; i < 5 ; i++) {
        num += '0' + rand() %10;
    }
return num;

}

string generatePin() {
    string pin;
    srand(time(0));
for (int i= 0; i < 5 ; i++) {
    pin += '0' + rand() %10;
}
return pin;
}

