#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>
using namespace std;

class Bank {
private:
    static int nextAccountNumber;
    int accountNumber;
    string firstName, lastName;
    string country, city;
    string currentCountry, currentCity, district, village, nearestAddress;
    string accountType;
    float balance = 0.0f;
    int year = 0, month = 0, day = 0;

public:
    Bank() {
        accountNumber = ++nextAccountNumber;
    }

    Bank(int accNum) : accountNumber(accNum) {
        if (accNum >= nextAccountNumber) {
            nextAccountNumber = accNum;
        }
    }

    int getAccountNumber() const { return accountNumber; }
    string getFullName() const { return firstName + " " + lastName; }
    float getBalance() const { return balance; }

    void openAccount();
    void depositMoney();
    void withdrawMoney();
    void displayAccountInfo() const;
    void updateAccountInfo();   // ? new feature

    void saveToFile(ofstream &out) const;
    void loadFromFile(ifstream &in);
};

int Bank::nextAccountNumber = 1000;

// ---------------- Functions ----------------
void Bank::openAccount() {
    cout << "\n--- Open New Account ---\n";
    cout << "Enter First Name: ";
    cin >> firstName;
    cout << "Enter Last Name: ";
    cin >> lastName;
    cout << "Enter Date of Birth (YYYY MM DD): ";
    cin >> year >> month >> day;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Country of Birth: ";
    getline(cin, country);
    cout << "Enter City of Birth: ";
    getline(cin, city);

    cout << "Enter Current Country: ";
    getline(cin, currentCountry);
    cout << "Enter Current City: ";
    getline(cin, currentCity);
    cout << "Enter Current District: ";
    getline(cin, district);
    cout << "Enter Village: ";
    getline(cin, village);
    cout << "Enter Nearest Famous Place: ";
    getline(cin, nearestAddress);

    cout << "Enter Account Type (Afghani / Dollar): ";
    getline(cin, accountType);

    cout << "\n? Congratulations " << firstName << " " << lastName
         << "! Your account has been created successfully.\n";
    cout << "?? Your Account Number is: " << accountNumber << "\n";
}

void Bank::depositMoney() {
    float amount;
    cout << "\n--- Deposit Money ---\n";
    cout << "Enter Amount to Deposit: ";
    cin >> amount;

    if (amount > 0) {
        balance += amount;
        cout << "? Deposit Successful! New Balance: " << balance << endl;
    } else {
        cout << "? Invalid amount. Deposit failed.\n";
    }
}

void Bank::withdrawMoney() {
    float amount;
    cout << "\n--- Withdraw Money ---\n";
    cout << "Enter Amount to Withdraw: ";
    cin >> amount;

    if (amount <= balance && amount > 0) {
        balance -= amount;
        cout << "? Withdrawal Successful! Remaining Balance: " << balance << endl;
    } else {
        cout << "? Insufficient balance or invalid amount.\n";
    }
}

void Bank::displayAccountInfo() const {
    cout << "\n--- Account Information ---\n";
    cout << "Account Number: " << accountNumber << endl;
    cout << "Full Name: " << firstName << " " << lastName << endl;
    cout << "Date of Birth: " << year << "/" << month << "/" << day << endl;
    cout << "Birth Place: " << country << ", " << city << endl;
    cout << "Current Address: " << currentCountry << ", " << currentCity
         << ", District: " << district << ", Village: " << village << endl;
    cout << "Nearest Landmark: " << nearestAddress << endl;
    cout << "Account Type: " << accountType << endl;
    cout << "Balance: " << balance << endl;
}

// ? NEW: Update Account Info
void Bank::updateAccountInfo() {
    int choice;
    cout << "\n--- Update Account Information ---\n";
    cout << "1. Update Current Address\n";
    cout << "2. Update Account Type\n";
    cout << "3. Update Name\n";
    cout << "Enter your choice: ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choice) {
        case 1:
            cout << "Enter New Current Country: ";
            getline(cin, currentCountry);
            cout << "Enter New Current City: ";
            getline(cin, currentCity);
            cout << "Enter New District: ";
            getline(cin, district);
            cout << "Enter New Village: ";
            getline(cin, village);
            cout << "Enter New Nearest Landmark: ";
            getline(cin, nearestAddress);
            cout << "? Address updated successfully!\n";
            break;
        case 2:
            cout << "Enter New Account Type (Afghani / Dollar): ";
            getline(cin, accountType);
            cout << "? Account type updated successfully!\n";
            break;
        case 3:
            cout << "Enter New First Name: ";
            getline(cin, firstName);
            cout << "Enter New Last Name: ";
            getline(cin, lastName);
            cout << "? Name updated successfully!\n";
            break;
        default:
            cout << "? Invalid choice!\n";
    }
}

void Bank::saveToFile(ofstream &out) const {
    out << accountNumber << endl
        << firstName << endl
        << lastName << endl
        << year << " " << month << " " << day << endl
        << country << endl
        << city << endl
        << currentCountry << endl
        << currentCity << endl
        << district << endl
        << village << endl
        << nearestAddress << endl
        << accountType << endl
        << balance << endl;
}

void Bank::loadFromFile(ifstream &in) {
    in >> accountNumber;
    in.ignore();
    getline(in, firstName);
    getline(in, lastName);
    in >> year >> month >> day;
    in.ignore();
    getline(in, country);
    getline(in, city);
    getline(in, currentCountry);
    getline(in, currentCity);
    getline(in, district);
    getline(in, village);
    getline(in, nearestAddress);
    getline(in, accountType);
    in >> balance;
    in.ignore();
}

// ---------------- System ----------------
class BankSystem {
private:
    vector<Bank> accounts;
    const int password = 888;

    Bank* findAccountByNumber(int accNum) {
        for (auto &acc : accounts) {
            if (acc.getAccountNumber() == accNum) {
                return &acc;
            }
        }
        return nullptr;
    }

public:
    void run();
    void loadAccounts();
    void saveAccounts();
};

void BankSystem::loadAccounts() {
    ifstream in("accounts.txt");
    if (!in) return;

    while (in.peek() != EOF) {
        int accNum;
        in >> accNum;
        if (!in) break;
        in.ignore();
        Bank account(accNum);
        account.loadFromFile(in);
        accounts.push_back(account);
    }
    in.close();
}

void BankSystem::saveAccounts() {
    ofstream out("accounts.txt");
    for (const auto &acc : accounts) {
        acc.saveToFile(out);
    }
    out.close();
}

void BankSystem::run() {
    loadAccounts();

    int choice;
    int enteredPassword;

    do {
        cout << "\n===== Banking Management System =====\n";
        cout << "1. Open Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Display Account Information\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Update Account Information\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        cout << "Enter Password: ";
        cin >> enteredPassword;

        if (enteredPassword == password) {
            switch (choice) {
                case 1: {
                    Bank newAccount;
                    newAccount.openAccount();
                    accounts.push_back(newAccount);
                    break;
                }
                case 2: {
                    int accNum;
                    cout << "Enter Account Number: ";
                    cin >> accNum;
                    Bank* acc = findAccountByNumber(accNum);
                    if (acc) acc->depositMoney();
                    else cout << "? Account not found.\n";
                    break;
                }
                case 3: {
                    int accNum;
                    cout << "Enter Account Number: ";
                    cin >> accNum;
                    Bank* acc = findAccountByNumber(accNum);
                    if (acc) acc->withdrawMoney();
                    else cout << "? Account not found.\n";
                    break;
                }
                case 4: {
                    int accNum;
                    cout << "Enter Account Number: ";
                    cin >> accNum;
                    Bank* acc = findAccountByNumber(accNum);
                    if (acc) acc->displayAccountInfo();
                    else cout << "? Account not found.\n";
                    break;
                }
                case 5: {
                    cout << "\n--- All Accounts ---\n";
                    for (const auto &acc : accounts) {
                        acc.displayAccountInfo();
                        cout << "-------------------------\n";
                    }
                    if (accounts.empty())
                        cout << "? No accounts found.\n";
                    break;
                }
                case 6: {
                    int accNum;
                    cout << "Enter Account Number to Update: ";
                    cin >> accNum;
                    Bank* acc = findAccountByNumber(accNum);
                    if (acc) acc->updateAccountInfo();
                    else cout << "? Account not found.\n";
                    break;
                }
                case 7:
                    saveAccounts();
                    cout << "?? Thank you for using the system. Data saved. Goodbye!\n";
                    return;
                default:
                    cout << "? Invalid choice. Try again.\n";
            }
        } else {
            cout << "? Incorrect password! Access denied.\n";
        }

    } while (true);
}

int main() {
    BankSystem system;
    system.run();
    return 0;
}

