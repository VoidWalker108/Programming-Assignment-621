

#ifndef TELLER_H
#define TELLER_H
#include <string>
using namespace std;

class Teller {
    private:
    string tellerID;
    string fullName;
    string encryptedPassword;
    string branchCode;

    public:
    Teller(string id="", string name="", string pass="", string branch="");
    bool authenticate(string id, string pass);
    string getBranchCode();
    string getName();

};
#endif