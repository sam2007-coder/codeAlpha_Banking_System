#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Customer {
public:
    string name;
};

class Transaction {
public:
    string type;
    double amount;
};

class Account {
public:
    Customer owner;
    double balance = 0;
    vector<Transaction> history;

    void deposit(double amount) {
        if (amount <= 0) { cout << "Invalid amount\n"; return; }
        balance += amount;
        history.push_back({"Deposit", amount});
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) { cout << "Invalid amount or low balance\n"; return false; }
        balance -= amount;
        history.push_back({"Withdraw", amount});
        return true;
    }

    void transfer(Account &to, double amount) {
        if (withdraw(amount)) to.deposit(amount);
    }

    void show() {
        cout << "\nName: " << owner.name << "\nBalance: " << balance << "\nRecent transactions:\n";
        int start = history.size() > 5 ? history.size() - 5 : 0;
        for (int i = start; i < (int)history.size(); i++)
            cout << "  " << history[i].type << " " << history[i].amount << "\n";
    }
};

int main() {
    vector<Account> accounts;
    int choice, n, m;
    double amount;

    while (true) {
        cout << "\n1.Create 2.Deposit 3.Withdraw 4.Transfer 5.View 0.Exit\nChoice: ";
        if (!(cin >> choice) || choice == 0) break;

        if (choice == 1) {
            Account a;
            cout << "Name: ";
            cin >> a.owner.name;
            accounts.push_back(a);
            cout << "Account number: " << accounts.size() << "\n";
            continue;
        }
        if (choice < 1 || choice > 5) { cout << "Invalid choice\n"; continue; }

        cout << "Account number: ";
        cin >> n;
        if (n < 1 || n > (int)accounts.size()) { cout << "Not found\n"; continue; }
        Account &a = accounts[n - 1];

        if (choice == 5) { a.show(); continue; }

        if (choice == 4) {
            cout << "To account number: ";
            cin >> m;
            if (m < 1 || m > (int)accounts.size() || m == n) { cout << "Not found\n"; continue; }
        }

        cout << "Amount: ";
        cin >> amount;
        if (choice == 2) a.deposit(amount);
        else if (choice == 3) a.withdraw(amount);
        else a.transfer(accounts[m - 1], amount);
    }
}
