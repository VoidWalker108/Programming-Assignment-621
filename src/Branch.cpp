

#include "Branch.h"

Branch::Branch(string code, string name, string loc) {
    branchCode = code;
    branchName = name;
    location = loc;
}
vector<Branch> Branch::getBranches() {
    vector<Branch> branches;
    Branch b1("BR001", "Durban Central", "Durban");
        branches.push_back(b1);
    Branch b2("BR002", "Johannesburg North", "Johannesburg");
        branches.push_back(b2);
    Branch b3("BR003", "Cape Town West", "Cape Town");
        branches.push_back(b3);
    return branches;
}

string Branch::getBranchName() {
    return branchName;
}
string Branch::getBranchCode() {
    return branchCode;
}