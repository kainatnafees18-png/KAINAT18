#include <iostream>
#include <string>
using namespace std;

class BankAccount {
private:
    string name;
    double balance;
public:
    // Constructor
    BankAccount(string n, double b) {
        cout << "  Creating account for " << n << endl;
        name = n;
        //Exception handling technique
        if (b < 0) {
            throw "  Error: Balance cannot be negative!";
        }

        balance = b;
        cout << "  Account created successfully!" << endl;
        cout << endl;
    }

    // Destructor
    ~BankAccount() {
        cout << "  Destroying account for " << name << endl;
    }

    void withdraw(double amount) {
         //Checking validation
        if (amount <= 0) {
            throw "  Error: Withdrawal amount must be positive!";
        }

        //Checking the balance
        if (amount > balance) {
            throw "  Error: Not enough money!";
        }

        balance -= amount;
        cout << "  Withdrawed amount is : " << amount << endl;
        cout << "  New balance is : " << balance << endl;
        cout << endl;
    }

    // Deposit function
    void deposit(double amount) {
        if (amount <= 0) {
            throw "  Error: Deposit amount must be positive!";
        }

        balance += amount;
        cout << "  Deposited :" << amount << endl;
        cout << "  New balance is : " << balance << endl;
        cout << endl;
    }

    // Account info
    void show() {
        cout << "\tAccount Information" << endl;
        cout << "Name: " << name << endl;
        cout << "Balance:" << balance << endl;
        cout << endl;
    }
};

int main() {
    BankAccount* account = nullptr;

    cout << "\t BANK ACCOUNT SYSTEM " << endl;

    // Get user input for account creation
    string userName;
    double initialBalance;

    cout << "  Enter account holder's name: ";
    getline(cin, userName);

    cout << "  Enter initial balance: ";
    cin >> initialBalance;
    cout << endl;
    //Exception handling technique
    // Try to create account with user input
    try {
        account = new BankAccount(userName, initialBalance);
        account->show();
    }
    //Exception handling technique
    catch (const char* error) {
        cout << "\n" << error << endl;
        delete account;
        account = nullptr;
    }

    // If account was created successfully then allow transactions
    if (account != nullptr) {
        int choice;

        do {
            cout << endl;
            cout << "\t MENU " << endl;
            cout << "1. Show Balance" << endl;
            cout << "2. Deposit Money" << endl;
            cout << "3. Withdraw Money" << endl;
            cout << "4. Exit" << endl;
            cout << "Enter your choice (1-4): ";
            cin >> choice;
            cout << endl;
            switch (choice) {
                //Show balance
            case 1:
                account->show();
                break;

                // Deposit
            case 2:
            {
                double amount;
                cout << "Enter amount to deposit: ";
                cin >> amount;

                try {
                    account->deposit(amount);
                }
                catch (const char* error) {
                    cout << "\n" << error << endl;
                }
            }
            break;

            case 3:
            {
                double amount;
                cout << "Enter amount to withdraw: ";
                cin >> amount;

                try {
                    account->withdraw(amount);
                }
                catch (const char* error) {
                    cout << "\n" << error << endl;
                }
            }
            break;

            case 4:
                cout << "  Thank you for banking with us!" << endl;
                cout << endl;
                break;

            default:
                cout << "  Invalid choice! Please try again." << endl;
            }

        } while (choice != 4);
    }

    // Cleanup
    cout << "  Cleaning memory" << endl;
    delete account;

    return 0;
}