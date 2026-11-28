#include <iostream>
#include <limits>
#include <fstream>
#include <string>
#include "include/FinanceManager.h"

using namespace std;

template <typename T>
bool read_input(T &value)
{
    if (cin >> value)
    {
        return true;
    }

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return false;
}

bool is_valid_date(string date)
{
    // Check the format YYYY-MM-DD
    if (date.length() != 10)
    {
        return false;
    }

    if (date[4] != '-' || date[7] != '-')
    {
        return false;
    }

    // Check that all other characters are digits
    for (int i = 0; i < date.length(); i++)
    {
        if (i == 4 || i == 7)
        {
            continue;
        }

        if (date[i] < '0' || date[i] > '9')
        {
            return false;
        }
    }

    int year = stoi(date.substr(0, 4));
    if (year == 0)
    {
        return false;
    }
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (month < 1 || month > 12)
    {
        return false;
    }

    int days_in_month[] =
        {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31};

    // Check for leap year
    if (year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0))
    {
        days_in_month[1] = 29;
    }

    if (day < 1 || day > days_in_month[month - 1])
    {
        return false;
    }

    return true;
}

int main()
{
    FinanceManager manager;

    int choice;

    while (true)
    {
        cout << "\n===== Personal Finance Tracker =====\n";
        cout << "1. Add Transaction\n";
        cout << "2. View Transactions\n";
        cout << "3. Financial Summary\n";
        cout << "4. Search Transaction by ID\n";
        cout << "5. Delete Transaction by ID\n";
        cout << "6. Update Transaction by ID\n";
        cout << "7. Filter Transactions by Category\n";
        cout << "8. Filter Transactions by Date\n";
        cout << "9. Exit\n";

        cout << "Enter your choice: ";

        if (!read_input(choice))
        {
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            cout << "\n===== Add Transaction =====\n";
            cout << "1. Income\n";
            cout << "2. Expense\n";
            cout << "Enter transaction type: ";

            int type_choice;

            if (!read_input(type_choice))
            {
                cout << "Invalid transaction type! Please enter a number.\n";
                break;
            }

            if (type_choice != 1 && type_choice != 2)
            {
                cout << "Invalid transaction type!\n";
                break;
            }

            long long amount;

            cout << "Enter amount in Rs.: ";

            if (!read_input(amount))
            {
                cout << "Invalid amount! Please enter a number.\n";
                break;
            }

            if (amount <= 0)
            {
                cout << "Amount must be greater than 0!\n";
                break;
            }

            string category;

            // Income categories
            if (type_choice == 1)
            {
                cout << "\n===== Income Categories =====\n";
                cout << "1. Salary\n";
                cout << "2. Scholarship\n";
                cout << "3. Freelance\n";
                cout << "4. Business\n";
                cout << "5. Gift\n";
                cout << "6. Other\n";
                cout << "Choose category: ";

                int category_choice;

                if (!read_input(category_choice))
                {
                    cout << "Invalid category! Please enter a number.\n";
                    break;
                }

                switch (category_choice)
                {
                case 1:
                    category = "Salary";
                    break;

                case 2:
                    category = "Scholarship";
                    break;

                case 3:
                    category = "Freelance";
                    break;

                case 4:
                    category = "Business";
                    break;

                case 5:
                    category = "Gift";
                    break;

                case 6:
                    category = "Other";
                    break;

                default:
                    cout << "Invalid category!\n";
                    break;
                }
            }

            // Expense categories
            else
            {
                cout << "\n===== Expense Categories =====\n";
                cout << "1. Food\n";
                cout << "2. Transport\n";
                cout << "3. Education\n";
                cout << "4. Shopping\n";
                cout << "5. Bills\n";
                cout << "6. Health\n";
                cout << "7. Entertainment\n";
                cout << "8. Other\n";
                cout << "Choose category: ";

                int category_choice;

                if (!read_input(category_choice))
                {
                    cout << "Invalid category! Please enter a number.\n";
                    break;
                }

                switch (category_choice)
                {
                case 1:
                    category = "Food";
                    break;

                case 2:
                    category = "Transport";
                    break;

                case 3:
                    category = "Education";
                    break;

                case 4:
                    category = "Shopping";
                    break;

                case 5:
                    category = "Bills";
                    break;

                case 6:
                    category = "Health";
                    break;

                case 7:
                    category = "Entertainment";
                    break;

                case 8:
                    category = "Other";
                    break;

                default:
                    cout << "Invalid category!\n";
                    break;
                }
            }

            if (category == "")
            {
                break;
            }

            string date;
            string description;

            cout << "Enter date (YYYY-MM-DD): ";
            cin >> date;

            if (!is_valid_date(date))
            {
                cout << "Invalid date! Please use YYYY-MM-DD.\n";
                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter description: ";
            getline(cin, description);

            TransactionType type;

            if (type_choice == 1)
            {
                type = TransactionType::Income;
            }
            else
            {
                type = TransactionType::Expense;
            }

            manager.add_transaction(
                type,
                amount * 100,
                category,
                date,
                description);

            manager.save_to_file();

            cout << "Transaction added successfully!\n";

            break;
        }

        case 2:
            cout << "\nTransaction Details:\n";

            if (manager.get_transaction_count() == 0)
            {
                cout << "No transactions found.\n";
            }
            else
            {
                for (const Transaction &transaction : manager.get_transactions())
                {
                    cout << "\nID: " << transaction.get_id() << endl;

                    if (transaction.get_type() == TransactionType::Income)
                    {
                        cout << "Type: Income" << endl;
                    }
                    else
                    {
                        cout << "Type: Expense" << endl;
                    }

                    cout << "Amount: Rs. "
                         << transaction.get_amount() / 100.0 << endl;

                    cout << "Category: "
                         << transaction.get_category() << endl;

                    cout << "Date: "
                         << transaction.get_date() << endl;

                    cout << "Description: "
                         << transaction.get_description() << endl;

                    cout << "-------------------------\n";
                }
            }

            break;

        case 3:
            cout << "\nFinancial Summary:\n";

            cout << "Total Income: Rs. "
                 << manager.get_total_income() / 100.0 << endl;

            cout << "Total Expenses: Rs. "
                 << manager.get_total_expenses() / 100.0 << endl;

            cout << "Balance: Rs. "
                 << manager.get_balance() / 100.0 << endl;

            break;

        case 4:
        {
            int search_id;

            cout << "Enter transaction ID to search: ";

            if (!read_input(search_id))
            {
                cout << "Invalid ID! Please enter a number.\n";
                break;
            }

            const Transaction *transaction =
                manager.find_transaction_by_id(search_id);

            if (transaction == nullptr)
            {
                cout << "Transaction not found!\n";
            }
            else
            {
                cout << "\n===== Transaction Found =====\n";

                cout << "ID: " << transaction->get_id() << endl;

                if (transaction->get_type() == TransactionType::Income)
                {
                    cout << "Type: Income\n";
                }
                else
                {
                    cout << "Type: Expense\n";
                }

                cout << "Amount: Rs. "
                     << transaction->get_amount() / 100.0 << endl;

                cout << "Category: "
                     << transaction->get_category() << endl;

                cout << "Date: "
                     << transaction->get_date() << endl;

                cout << "Description: "
                     << transaction->get_description() << endl;
            }

            break;
        }

        case 5:
        {
            int delete_id;

            cout << "Enter transaction ID to delete: ";

            if (!read_input(delete_id))
            {
                cout << "Invalid ID! Please enter a number.\n";
                break;
            }

            bool deleted = manager.delete_transaction_by_id(delete_id);

            if (deleted)
            {
                manager.save_to_file();

                cout << "Transaction deleted successfully!\n";
            }
            else
            {
                cout << "Transaction not found!\n";
            }

            break;
        }

        case 6:
        {
            int update_id;
            int type_choice;
            int category_choice;

            long long amount;

            string category;
            string date;
            string description;

            cout << "Enter transaction ID to update: ";

            if (!read_input(update_id))
            {
                cout << "Invalid ID! Please enter a number.\n";
                break;
            }

            cout << "\n===== Update Transaction =====\n";
            cout << "1. Income\n";
            cout << "2. Expense\n";
            cout << "Enter transaction type: ";

            if (!read_input(type_choice))
            {
                cout << "Invalid transaction type! Please enter a number.\n";
                break;
            }

            if (type_choice != 1 && type_choice != 2)
            {
                cout << "Invalid transaction type!\n";
                break;
            }

            cout << "Enter updated amount in Rs.: ";

            if (!read_input(amount))
            {
                cout << "Invalid amount! Please enter a number.\n";
                break;
            }

            if (amount <= 0)
            {
                cout << "Amount must be greater than zero!\n";
                break;
            }

            // Income categories
            if (type_choice == 1)
            {
                cout << "\n===== Income Categories =====\n";
                cout << "1. Salary\n";
                cout << "2. Scholarship\n";
                cout << "3. Freelance\n";
                cout << "4. Business\n";
                cout << "5. Gift\n";
                cout << "6. Other\n";
                cout << "Enter category: ";

                if (!read_input(category_choice))
                {
                    cout << "Invalid category! Please enter a number.\n";
                    break;
                }

                switch (category_choice)
                {
                case 1:
                    category = "Salary";
                    break;

                case 2:
                    category = "Scholarship";
                    break;

                case 3:
                    category = "Freelance";
                    break;

                case 4:
                    category = "Business";
                    break;

                case 5:
                    category = "Gift";
                    break;

                case 6:
                    category = "Other";
                    break;

                default:
                    cout << "Invalid category!\n";
                    break;
                }

                if (category_choice < 1 || category_choice > 6)
                {
                    break;
                }
            }

            // Expense categories
            else
            {
                cout << "\n===== Expense Categories =====\n";
                cout << "1. Food\n";
                cout << "2. Transport\n";
                cout << "3. Education\n";
                cout << "4. Shopping\n";
                cout << "5. Bills\n";
                cout << "6. Health\n";
                cout << "7. Entertainment\n";
                cout << "8. Other\n";
                cout << "Enter category: ";

                if (!read_input(category_choice))
                {
                    cout << "Invalid category! Please enter a number.\n";
                    break;
                }

                switch (category_choice)
                {
                case 1:
                    category = "Food";
                    break;

                case 2:
                    category = "Transport";
                    break;

                case 3:
                    category = "Education";
                    break;

                case 4:
                    category = "Shopping";
                    break;

                case 5:
                    category = "Bills";
                    break;

                case 6:
                    category = "Health";
                    break;

                case 7:
                    category = "Entertainment";
                    break;

                case 8:
                    category = "Other";
                    break;

                default:
                    cout << "Invalid category!\n";
                    break;
                }

                if (category_choice < 1 || category_choice > 8)
                {
                    break;
                }
            }

            cout << "Enter updated date (YYYY-MM-DD): ";
            cin >> date;
            if (!is_valid_date(date))
            {
                cout << "Invalid date! Please use YYYY-MM-DD.\n";
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter updated description: ";
            getline(cin, description);

            TransactionType type;

            if (type_choice == 1)
            {
                type = TransactionType::Income;
            }
            else
            {
                type = TransactionType::Expense;
            }

            bool updated = manager.update_transaction_by_id(
                update_id,
                type,
                amount * 100,
                category,
                date,
                description);

            if (updated)
            {
                manager.save_to_file();

                cout << "Transaction updated successfully!\n";
            }
            else
            {
                cout << "Transaction not found!\n";
            }

            break;
        }

        case 7:
        {
            int category_choice;
            string category;

            cout << "\n===== Filter by Category =====\n";
            cout << "1. Salary\n";
            cout << "2. Scholarship\n";
            cout << "3. Freelance\n";
            cout << "4. Business\n";
            cout << "5. Gift\n";
            cout << "6. Food\n";
            cout << "7. Transport\n";
            cout << "8. Education\n";
            cout << "9. Shopping\n";
            cout << "10. Bills\n";
            cout << "11. Health\n";
            cout << "12. Entertainment\n";
            cout << "13. Other\n";

            cout << "Choose category: ";

            if (!read_input(category_choice))
            {
                cout << "Invalid category! Please enter a number.\n";
                break;
            }

            switch (category_choice)
            {
            case 1:
                category = "Salary";
                break;

            case 2:
                category = "Scholarship";
                break;

            case 3:
                category = "Freelance";
                break;

            case 4:
                category = "Business";
                break;

            case 5:
                category = "Gift";
                break;

            case 6:
                category = "Food";
                break;

            case 7:
                category = "Transport";
                break;

            case 8:
                category = "Education";
                break;

            case 9:
                category = "Shopping";
                break;

            case 10:
                category = "Bills";
                break;

            case 11:
                category = "Health";
                break;

            case 12:
                category = "Entertainment";
                break;

            case 13:
                category = "Other";
                break;

            default:
                cout << "Invalid category!\n";
                break;
            }

            if (category_choice < 1 || category_choice > 13)
            {
                break;
            }

            manager.filter_by_category(category);

            break;
        }

        case 8:
        {
            string date;

            cout << "\n===== Filter by Date =====\n";
            cout << "Enter date (YYYY-MM-DD): ";
            cin >> date;

            if (!is_valid_date(date))
            {
                cout << "Invalid date! Please use YYYY-MM-DD.\n";
                break;
            }

            manager.filter_by_date(date);

            break;
        }

        case 9:
            cout << "Exiting Finance Tracker...\n";
            return 0;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}