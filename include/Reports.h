

#ifndef REPORTS_H
#define REPORTS_H

#include <vector>
#include  <string>
#include "Transaction.h"
#include "Account.h"
#include "Branch.h"

class Reports {
    public :
    static void generateDailyTransactionReport(const std::vector<Transaction>& transactions);
    static void generateCustomerAccountSummary(const std::vector<Account*>& customers);
    static void generateBranchPerformanceReport(const std::vector<Branch>& branches, const std:: vector<Account*> & customer, 
    const std::vector<Transaction>& transactions);

};

#endif