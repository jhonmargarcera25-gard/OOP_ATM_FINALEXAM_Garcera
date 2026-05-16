#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

// --- Class 1: Account (Humahawak ng data) ---
class Account {
private:
    string id;
    string name;
    string pin;
    double balance;

public:
    Account(string id, string name, string pin, double balance) 
        : id(id), name(name), pin(pin), balance(balance) {}

    // binibigay yung security at identification
    string getName() const { return name; }
    string getPin() const { return pin; }
    double getBalance() const { return balance; }
    string getId() const { return id; }

    // Para ito sa Banking Operations
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\n[Success] Deposited $" << fixed << setprecision(2) << amount << endl;
        } else {
            cout << "\n[Error] Invalid deposit amount." << endl;
        }
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "\n[Error] Insufficient funds! Available: $" << fixed << setprecision(2) << balance << endl;
            return false;
        } else if (amount <= 0) {
            cout << "\n[Error] Please enter a positive amount." << endl;
            return false;
        }
        balance -= amount;
        cout << "\n[Success] Withdrew $" << fixed << setprecision(2) << amount << endl;
        return true;
    }

    void changePin(string newPin) {
        pin = newPin;
        cout << "\n[Success] PIN updated successfully!" << endl;
    }

    // Tumutulong ito para ma format yung data para sa saving text file
    string toFileData() const {
        return id + "," + name + "," + pin + "," + to_string(balance);
    }
};

// --- Class 2: ATM System (Managing the interface and file I/O) ---
class ATM {
private:
    vector<Account> accounts;
    int currentAccountIndex = -1;
    const string fileName = "accounts.txt";

public:
    // Load data from file at startup
void loadAccounts() {
        ifstream file(fileName);
        if (!file.is_open()) return;

        string id, name, pin;
        double balance;
        
        // Gagamit tayo nito (>>) para sa space separator
        while (file >> id >> name >> pin >> balance) {
            accounts.push_back(Account(id, name, pin, balance));
        }
        file.close();
    }

    void saveAccounts() {
        ofstream file(fileName);
        for (const auto& acc : accounts) {
            // I-save din pabalik na space ang separator
            file << acc.getId() << " " 
                 << acc.getName() << " " 
                 << acc.getPin() << " " 
                 << acc.getBalance() << endl;
        }
        file.close();
    }

    // Authentication Logic
    bool login() {
        string inputName, inputPin;
        cout << "==================================\n";
        cout << "       WELCOME TO THE BANK        \n";
        cout << "==================================\n";
        cout << "Enter Account Name: ";
        cin >> inputName;
        cout << "Enter 4-Digit PIN: ";
        cin >> inputPin;

        for (int i = 0; i < (int)accounts.size(); i++) {
            if (accounts[i].getName() == inputName && accounts[i].getPin() == inputPin) {
                currentAccountIndex = i;
                return true;
            }
        }
        return false;
    }

    // User interaction loop
    void startSession() {
        int choice;
        Account& user = accounts[currentAccountIndex];
        cout << "\nLogin Successful! Welcome back, " << user.getName() << ".\n";

        do {
            cout << "\n--- ATM MAIN MENU ---\n";
            cout << "1. Check Balance\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Change PIN\n";
            cout << "5. Logout & Exit\n";
            cout << "Selection: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    cout << "\nYour Current Balance: $" << fixed << setprecision(2) << user.getBalance() << endl;
                    break;
                case 2: {
                    double dAmt;
                    cout << "Enter amount to deposit: ";
                    cin >> dAmt;
                    user.deposit(dAmt);
                    break;
                }
                case 3: {
                    double wAmt;
                    cout << "Enter amount to withdraw: ";
                    cin >> wAmt;
                    user.withdraw(wAmt);
                    break;
                }
                case 4: {
                    string newPin;
                    cout << "Enter new 4-digit PIN: ";
                    cin >> newPin;
                    user.changePin(newPin);
                    break;
                }
                case 5:
                    cout << "\nThank you for using our ATM. Saving data...\n";
                    saveAccounts();
                    break;
                default:
                    cout << "\nInvalid selection. Try again.\n";
            }
        } while (choice != 5);
    }
};

// --- Main Function ---
int main() {
    ATM bankSystem;
    bankSystem.loadAccounts();

    if (bankSystem.login()) {
        bankSystem.startSession();
    } else {
        cout << "\n[Access Denied] Incorrect name or PIN.\n";
    }

    return 0;
}