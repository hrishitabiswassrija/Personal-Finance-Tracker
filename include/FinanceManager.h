
#ifndef FINANCEMANAGER_H
#define FINANCEMANAGER_H

#include "Transaction.h"
#include <vector>
#include <string>
using namespace std;

class FinanceManager
{
private:
    vector<Transaction> transactions;
    int next_id;

public:
    FinanceManager();

    void add_transaction(TransactionType type, long long amount,
                         string category, string date, string description);

    int get_transaction_count();

    const vector<Transaction> &get_transactions();
    const Transaction *find_transaction_by_id(int id) const;
    bool update_transaction_by_id(
        int id,
        TransactionType type,
        long long amount,
        string category,
        string date,
        string description);
    bool delete_transaction_by_id(int id);

    long long get_total_income();
    long long get_total_expenses();
    long long get_balance();
    void save_to_file() const;
    void load_from_file();
    void filter_by_category(string category) const;
    void filter_by_date(string date) const;
};

#endif
