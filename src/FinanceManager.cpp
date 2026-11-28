#include "../include/FinanceManager.h"
#include <fstream>
#include <string>
#include <iostream>
#include <sstream>

string escape_csv_field(string field)
{
    bool needs_quotes = false;
    string result = "";

    for (char ch : field)
    {
        if (ch == ',' || ch == '"')
        {
            needs_quotes = true;
        }

        if (ch == '"')
        {
            result += '"';
        }

        result += ch;
    }

    if (needs_quotes)
    {
        result = '"' + result + '"';
    }

    return result;
}

vector<string> parse_csv_line(string line)
{
    vector<string> fields;
    string field = "";
    bool inside_quotes = false;

    for (int i = 0; i < line.length(); i++)
    {
        char ch = line[i];

        if (ch == '"')
        {
            if (inside_quotes && i + 1 < line.length() && line[i + 1] == '"')
            {
                field += '"';
                i++;
            }
            else
            {
                inside_quotes = !inside_quotes;
            }
        }
        else if (ch == ',' && !inside_quotes)
        {
            fields.push_back(field);
            field = "";
        }
        else
        {
            field += ch;
        }
    }

    fields.push_back(field);

    return fields;
}

FinanceManager::FinanceManager()
{
    next_id = 1;

    load_from_file();
}

void FinanceManager::load_from_file()
{
    ifstream file("data/transactions.csv");

    if (!file.is_open())
    {
        return;
    }

    string line;

    // Skip the first line (CSV header)
    getline(file, line);

    while (getline(file, line))
    {

        vector<string> fields = parse_csv_line(line);

        if (fields.size() != 6)
        {
            continue;
        }

        string id_string = fields[0];
        string type_string = fields[1];
        string amount_string = fields[2];
        string category = fields[3];
        string date = fields[4];
        string description = fields[5];

        int id = stoi(id_string);
        long long amount = stoll(amount_string);

        TransactionType type;

        if (type_string == "Income")
        {
            type = TransactionType::Income;
        }
        else
        {
            type = TransactionType::Expense;
        }

        Transaction transaction(
            id,
            type,
            amount,
            category,
            date,
            description);

        transactions.push_back(transaction);

        if (id >= next_id)
        {
            next_id = id + 1;
        }
    }

    file.close();
}

void FinanceManager::add_transaction(TransactionType type, long long amount,
                                     string category, string date, string description)
{
    Transaction new_transaction(next_id, type, amount,
                                category, date, description);

    transactions.push_back(new_transaction);

    next_id++;
}

int FinanceManager::get_transaction_count()
{
    return static_cast<int>(transactions.size());
}
const vector<Transaction> &FinanceManager::get_transactions()
{
    return transactions;
}
long long FinanceManager::get_total_income()
{
    long long total_income = 0;

    for (const Transaction &transaction : transactions)
    {
        if (transaction.get_type() == TransactionType::Income)
        {
            total_income += transaction.get_amount();
        }
    }

    return total_income;
}
long long FinanceManager::get_total_expenses()
{
    long long total_expenses = 0;

    for (const Transaction &transaction : transactions)
    {
        if (transaction.get_type() == TransactionType::Expense)
        {
            total_expenses += transaction.get_amount();
        }
    }

    return total_expenses;
}
long long FinanceManager::get_balance()
{
    return get_total_income() - get_total_expenses();
}

void FinanceManager::save_to_file() const
{
    ofstream file("data/transactions.csv");

    if (!file.is_open())
    {
        cout << "Error opening transaction file!\n";
        return;
    }

    file << "ID,Type,Amount,Category,Date,Description\n";

    for (const Transaction &transaction : transactions)
    {
        string type;

        if (transaction.get_type() == TransactionType::Income)
        {
            type = "Income";
        }
        else
        {
            type = "Expense";
        }

        file << transaction.get_id() << ","
             << type << ","
             << transaction.get_amount() << ","
             << escape_csv_field(transaction.get_category()) << ","
             << transaction.get_date() << ","
             << escape_csv_field(transaction.get_description())
             << "\n";
    }

    file.close();

    cout << "Transactions saved successfully!\n";
}

const Transaction *FinanceManager::find_transaction_by_id(int id) const
{
    for (const Transaction &transaction : transactions)
    {
        if (transaction.get_id() == id)
        {
            return &transaction;
        }
    }

    return nullptr;
}

bool FinanceManager::delete_transaction_by_id(int id)
{
    for (int i = 0; i < transactions.size(); i++)
    {
        if (transactions[i].get_id() == id)
        {
            transactions.erase(transactions.begin() + i);

            return true;
        }
    }

    return false;
}

bool FinanceManager::update_transaction_by_id(
    int id,
    TransactionType type,
    long long amount,
    string category,
    string date,
    string description)
{
    for (int i = 0; i < transactions.size(); i++)
    {
        if (transactions[i].get_id() == id)
        {
            transactions[i] = Transaction(
                id,
                type,
                amount,
                category,
                date,
                description);

            return true;
        }
    }

    return false;
}

void FinanceManager::filter_by_category(string category) const
{
    bool found = false;

    cout << "\n===== Transactions in " << category << " =====\n";

    for (const Transaction &transaction : transactions)
    {
        if (transaction.get_category() == category)
        {
            found = true;

            cout << "\nTransaction ID: " << transaction.get_id();

            if (transaction.get_type() == TransactionType::Income)
            {
                cout << "\nType: Income";
            }
            else
            {
                cout << "\nType: Expense";
            }

            cout << "\nAmount: Rs. "
                 << transaction.get_amount() / 100.0;

            cout << "\nCategory: " << transaction.get_category();
            cout << "\nDate: " << transaction.get_date();
            cout << "\nDescription: " << transaction.get_description();

            cout << "\n-------------------------\n";
        }
    }

    if (!found)
    {
        cout << "No transactions found in this category.\n";
    }
}

void FinanceManager::filter_by_date(string date) const
{
    bool found = false;

    cout << "\n===== Transactions on " << date << " =====\n";

    for (const Transaction &transaction : transactions)
    {
        if (transaction.get_date() == date)
        {
            found = true;

            cout << "\nTransaction ID: " << transaction.get_id();

            if (transaction.get_type() == TransactionType::Income)
            {
                cout << "\nType: Income";
            }
            else
            {
                cout << "\nType: Expense";
            }

            cout << "\nAmount: Rs. "
                 << transaction.get_amount() / 100.0;

            cout << "\nCategory: " << transaction.get_category();
            cout << "\nDate: " << transaction.get_date();
            cout << "\nDescription: " << transaction.get_description();

            cout << "\n-------------------------\n";
        }
    }

    if (!found)
    {
        cout << "No transactions found on this date.\n";
    }
}
