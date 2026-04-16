

#ifndef UTILS_H
#define UTILS_H

#include <string>
using namespace std;

//Utils is for all the validation, encryption, and generation
//Its easier to work with seperately (in this file called Utils) than spread accross the code.
string encryptPin (string pin);
string decryptPin (string encrypted);
bool validateID(string id);
bool validateContact(string contact);
bool validateEmail(string email);
bool validateDOB (string dob);
string generateAccountNumber(string accType, string branch);
string generatePin();



#endif