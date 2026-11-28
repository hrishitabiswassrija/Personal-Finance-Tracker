#include "../include/Transaction.h"

Transaction::Transaction(int id, TransactionType type, long long amount,
                         string category, string date, string description)
{
    this->id = id;
    this->type = type;
    this->amount = amount;
    this->category = category;
    this->date = date;
    this->description = description;
}

int Transaction::get_id() const
{
    return id;
}

TransactionType Transaction::get_type() const
{
    return type;
}

long long Transaction::get_amount() const
{
    return amount;
}

string Transaction::get_category() const
{
    return category;
}

string Transaction::get_date() const
{
    return date;
}

string Transaction::get_description() const
{
    return description;
}