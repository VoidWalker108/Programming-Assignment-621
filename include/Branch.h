

#ifndef BRANCH_H
#define BRANCH_H
#include <vector>
#include <string>
using namespace std;


/*Consider:

struct Branch{
string code;
string name;
string location
};

            */
class Branch {
public:
    string branchCode; //For branch details
    string branchName;
    string location;
    
    
    Branch(string code="", string name="", string loc="");
    vector<Branch> getBranches();

    string getBranchName();
    string getBranchCode();

};
#endif