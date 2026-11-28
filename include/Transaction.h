
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

enum class TransactionType
{
    Income,
    Expense
};

class Transaction
{
private:
    int id;
    TransactionType type;
    long long amount;
    string category;
    string date;
    string description;

public:
    Transaction(int id, TransactionType type, long long amount,
                string category, string date, string description);

    int get_id() const;
    TransactionType get_type() const;
    long long get_amount() const;
    string get_category() const;
    string get_date() const;
    string get_description() const;
};

#endif
