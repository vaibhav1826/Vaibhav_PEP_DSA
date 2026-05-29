#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <string>
using namespace std;

class SplitIt {
    
    struct Person {
        string name;
        long long amount;

        Person(string n, long long a) {
            name = n;
            amount = a;
        }
    };

    unordered_map<string, long long> balance;

public:

    void addTransaction(string from, string to, long long amount) {

        // Sender pays
        balance[from] -= amount;

        // Receiver gets money
        balance[to] += amount;

        cout << "Amount ₹" << amount
             << " Sent from: " << from
             << " To: " << to << "'s Account.\n";
    }

    void settle() {

        // Max heap for receivers
        priority_queue<pair<long long, string>> receive;

        // Max heap for payers
        priority_queue<pair<long long, string>> pay;

        // Separate debtors and creditors
        for (auto &entry : balance) {

            if (entry.second > 0) {
                receive.push({entry.second, entry.first});
            }

            else if (entry.second < 0) {
                pay.push({-entry.second, entry.first});
            }
        }

        cout << "\nStarting Settlement...\n\n";

        int totalTransactions = 0;

        while (!pay.empty() && !receive.empty()) {

            auto payer = pay.top();
            pay.pop();

            auto receiver = receive.top();
            receive.pop();

            long long amount =
                min(payer.first, receiver.first);

            cout << payer.second
                 << " pays "
                 << receiver.second
                 << " ₹" << amount << endl;

            totalTransactions++;

            payer.first -= amount;
            receiver.first -= amount;

            // Still needs to pay
            if (payer.first > 0) {
                pay.push(payer);
            }

            // Still needs to receive
            if (receiver.first > 0) {
                receive.push(receiver);
            }
        }

        cout << "\nTotal Transactions Required: "
             << totalTransactions << endl;

        cout << "====================================\n";

        balance.clear();
    }

    void currentStatus() {

        cout << "\nCurrent Balance Sheet:\n\n";

        for (auto &entry : balance) {

            cout << "Name: "
                 << entry.first
                 << "\tBalance: "
                 << entry.second
                 << endl;
        }

        cout << "\nBalance Printed.\n";
    }
};

int main() {

    bool run = true;

    SplitIt app;

    cout << "\n\nWelcome to SplitIt\n";
    cout << "App for settling debts optimally.\n\n";

    while (run) {

        cout << "Press 1 to add transaction...\n";
        cout << "Press 2 to settle transactions...\n";
        cout << "Press 3 to print current status...\n";
        cout << "Press 4 to close app...\n";

        int inp;
        cin >> inp;

        switch (inp) {

            case 1: {

                string from, to;
                long long amount;

                cin.ignore();

                cout << "Enter sender name (From): ";
                getline(cin, from);

                cout << "Enter receiver name (To): ";
                getline(cin, to);

                cout << "Enter amount: ";
                cin >> amount;

                app.addTransaction(from, to, amount);

                cout << endl;

                break;
            }

            case 2:

                app.settle();

                cout << "\nTransactions Settled.\n\n";

                break;

            case 3:

                app.currentStatus();

                cout << "\nTransaction Status Printed.\n\n";

                break;

            case 4:

                cout << "\nClosing App...\n";

                run = false;

                break;

            default:

                cout << "\nWrong Input.\n\n";

                break;
        }
    }

    return 0;
}