/*
 * ====================================================================
 *  CodeAlpha C++ Programming Internship - Task 4: Banking System
 *  (Single-file version for easy VS Code compile & run)
 * ====================================================================
 *  Features:
 *   - OOP: Abstraction, Inheritance, Polymorphism, Encapsulation
 *   - Two account types: Savings (interest, min balance) & Current (overdraft)
 *   - Deposit, Withdraw, Fund Transfer
 *   - Transaction history per account
 *   - File persistence (data survives program restarts)
 *   - Admin Panel: view all data, apply interest, freeze accounts, stats
 * ====================================================================
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <fstream>
#include <sstream>
#include <ctime>
#include <limits>
#include <sys/stat.h>

using namespace std;

// ==================== Account.h content ====================
// Abstract Base Class - demonstrates ABSTRACTION & POLYMORPHISM
class Account {
protected:
    string accountNumber;
    string customerId;
    double balance;
    bool isActive;

public:
    Account(string accNum, string custId, double initialBalance)
        : accountNumber(accNum), customerId(custId), balance(initialBalance), isActive(true) {}

    virtual ~Account() {}

    // Pure virtual functions -> must be implemented by derived classes
    virtual bool withdraw(double amount) = 0;
    virtual double calculateInterest() = 0;
    virtual string getAccountType() const = 0;
    virtual double getMinBalance() const = 0;

    // Common functions for all account types
    virtual bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    string getAccountNumber() const { return accountNumber; }
    string getCustomerId() const { return customerId; }
    double getBalance() const { return balance; }
    bool getIsActive() const { return isActive; }

    void setBalance(double b) { balance = b; }
    void deactivate() { isActive = false; }
    void activate() { isActive = true; }

    virtual void displayInfo() const {
        cout << left << setw(15) << accountNumber
             << setw(15) << getAccountType()
             << setw(15) << customerId
             << "Rs. " << fixed << setprecision(2) << balance
             << (isActive ? "" : "  [FROZEN]") << endl;
    }
};

// Savings Account - earns interest, must maintain minimum balance
class SavingsAccount : public Account {
private:
    double interestRate;   // annual %
    double minBalance;

public:
    SavingsAccount(string accNum, string custId, double initialBalance,
                   double rate = 4.0, double minBal = 500.0)
        : Account(accNum, custId, initialBalance), interestRate(rate), minBalance(minBal) {}

    bool withdraw(double amount) override {
        if (amount <= 0) return false;
        if (!isActive) return false;
        if (balance - amount < minBalance) return false; // rule: must maintain min balance
        balance -= amount;
        return true;
    }

    double calculateInterest() override {
        return balance * (interestRate / 100.0) / 12.0; // monthly interest
    }

    string getAccountType() const override { return "Savings"; }
    double getMinBalance() const override { return minBalance; }
    double getInterestRate() const { return interestRate; }
};

// Current Account - no interest, allows overdraft up to a limit
class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    CurrentAccount(string accNum, string custId, double initialBalance,
                   double odLimit = 10000.0)
        : Account(accNum, custId, initialBalance), overdraftLimit(odLimit) {}

    bool withdraw(double amount) override {
        if (amount <= 0) return false;
        if (!isActive) return false;
        if (balance - amount < -overdraftLimit) return false; // rule: overdraft limit
        balance -= amount;
        return true;
    }

    double calculateInterest() override {
        return 0.0; // current accounts don't earn interest
    }

    string getAccountType() const override { return "Current"; }
    double getMinBalance() const override { return -overdraftLimit; }
    double getOverdraftLimit() const { return overdraftLimit; }
};

// ==================== Transaction.h content ====================
class Transaction {
private:
    string transactionId;
    string accountNumber;
    string type;        // DEPOSIT, WITHDRAW, TRANSFER_IN, TRANSFER_OUT, INTEREST
    double amount;
    double balanceAfter;
    string timestamp;
    string remarks;

public:
    Transaction() {}

    Transaction(string id, string accNum, string t, double amt, double balAfter,
                string time, string rem = "")
        : transactionId(id), accountNumber(accNum), type(t), amount(amt),
          balanceAfter(balAfter), timestamp(time), remarks(rem) {}

    string getTransactionId() const { return transactionId; }
    string getAccountNumber() const { return accountNumber; }
    string getType() const { return type; }
    double getAmount() const { return amount; }
    double getBalanceAfter() const { return balanceAfter; }
    string getTimestamp() const { return timestamp; }
    string getRemarks() const { return remarks; }

    void display() const {
        cout << left << setw(10) << transactionId
             << setw(12) << type
             << "Rs. " << setw(12) << fixed << setprecision(2) << amount
             << "Bal: Rs. " << setw(12) << balanceAfter
             << setw(20) << timestamp
             << remarks << endl;
    }

    // Serialize to a pipe-delimited line for file storage
    string toFileString() const {
        return transactionId + "|" + accountNumber + "|" + type + "|" +
               to_string(amount) + "|" + to_string(balanceAfter) + "|" +
               timestamp + "|" + remarks;
    }
};

// ==================== Customer.h content ====================
class Customer {
private:
    string customerId;
    string name;
    string email;
    string phone;
    vector<string> accountNumbers;

public:
    Customer() {}

    Customer(string id, string n, string e, string p)
        : customerId(id), name(n), email(e), phone(p) {}

    string getCustomerId() const { return customerId; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
    vector<string> getAccountNumbers() const { return accountNumbers; }

    void addAccount(const string& accNum) { accountNumbers.push_back(accNum); }

    void displayInfo() const {
        cout << "Customer ID : " << customerId << endl;
        cout << "Name        : " << name << endl;
        cout << "Email       : " << email << endl;
        cout << "Phone       : " << phone << endl;
        cout << "Accounts    : ";
        if (accountNumbers.empty()) cout << "None";
        for (size_t i = 0; i < accountNumbers.size(); i++) {
            cout << accountNumbers[i];
            if (i != accountNumbers.size() - 1) cout << ", ";
        }
        cout << endl;
    }
};

// ==================== Bank.h content ====================
class Bank {
private:
    map<string, Customer> customers;                 // key: customerId
    map<string, shared_ptr<Account>> accounts;        // key: accountNumber
    vector<Transaction> transactions;

    int customerCounter;
    int accountCounter;
    int transactionCounter;

    string dataDir;

    string generateCustomerId();
    string generateAccountNumber();
    string generateTransactionId();
    string getCurrentTimestamp();

    void logTransaction(const string& accNum, const string& type,
                         double amount, double balAfter, const string& remarks);

public:
    Bank(string dataDirectory = "data");

    // Customer management
    string registerCustomer(string name, string email, string phone);
    Customer* findCustomer(const string& customerId);
    void listAllCustomers();

    // Account management
    string openAccount(const string& customerId, const string& type,
                        double initialDeposit, double extraParam);
    shared_ptr<Account> findAccount(const string& accountNumber);
    void listAllAccounts();
    void listAccountsOfCustomer(const string& customerId);

    // Transactions
    bool deposit(const string& accountNumber, double amount);
    bool withdraw(const string& accountNumber, double amount);
    bool transfer(const string& fromAcc, const string& toAcc, double amount);
    void showTransactionHistory(const string& accountNumber);

    // Admin functions
    void applyInterestToAllSavings();
    void freezeAccount(const string& accountNumber);
    void unfreezeAccount(const string& accountNumber);
    void bankStatistics();
    void listAllTransactions();

    // Persistence
    void saveAll();
    void loadAll();
};

// ==================== Bank.cpp content ====================
Bank::Bank(string dataDirectory) : customerCounter(1000), accountCounter(1000),
                                    transactionCounter(1), dataDir(dataDirectory) {
    mkdir(dataDir.c_str(), 0777);
    loadAll();
}

string Bank::generateCustomerId() {
    customerCounter++;
    return "CUST" + to_string(customerCounter);
}

string Bank::generateAccountNumber() {
    accountCounter++;
    return "ACC" + to_string(accountCounter);
}

string Bank::generateTransactionId() {
    transactionCounter++;
    return "TXN" + to_string(transactionCounter);
}

string Bank::getCurrentTimestamp() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << setfill('0') << setw(2) << ltm->tm_mday << "-"
       << setw(2) << (1 + ltm->tm_mon) << "-" << (1900 + ltm->tm_year) << " "
       << setw(2) << ltm->tm_hour << ":" << setw(2) << ltm->tm_min;
    return ss.str();
}

void Bank::logTransaction(const string& accNum, const string& type,
                           double amount, double balAfter, const string& remarks) {
    Transaction t(generateTransactionId(), accNum, type, amount, balAfter,
                  getCurrentTimestamp(), remarks);
    transactions.push_back(t);
}

// ---------------- Customer Management ----------------

string Bank::registerCustomer(string name, string email, string phone) {
    string id = generateCustomerId();
    Customer c(id, name, email, phone);
    customers[id] = c;
    return id;
}

Customer* Bank::findCustomer(const string& customerId) {
    auto it = customers.find(customerId);
    if (it == customers.end()) return nullptr;
    return &(it->second);
}

void Bank::listAllCustomers() {
    if (customers.empty()) {
        cout << "No customers registered yet.\n";
        return;
    }
    cout << "\n--- All Customers ---\n";
    cout << left << setw(12) << "ID" << setw(20) << "Name" << setw(25) << "Email" << "Phone\n";
    cout << string(70, '-') << endl;
    for (auto& p : customers) {
        Customer& c = p.second;
        cout << left << setw(12) << c.getCustomerId() << setw(20) << c.getName()
             << setw(25) << c.getEmail() << c.getPhone() << endl;
    }
}

// ---------------- Account Management ----------------

string Bank::openAccount(const string& customerId, const string& type,
                          double initialDeposit, double extraParam) {
    Customer* c = findCustomer(customerId);
    if (!c) return "";

    string accNum = generateAccountNumber();
    shared_ptr<Account> acc;

    if (type == "Savings" || type == "savings" || type == "S" || type == "s") {
        double rate = (extraParam > 0) ? extraParam : 4.0;
        acc = make_shared<SavingsAccount>(accNum, customerId, initialDeposit, rate, 500.0);
    } else {
        double odLimit = (extraParam > 0) ? extraParam : 10000.0;
        acc = make_shared<CurrentAccount>(accNum, customerId, initialDeposit, odLimit);
    }

    accounts[accNum] = acc;
    c->addAccount(accNum);

    if (initialDeposit > 0) {
        logTransaction(accNum, "DEPOSIT", initialDeposit, initialDeposit, "Initial deposit");
    }

    return accNum;
}

shared_ptr<Account> Bank::findAccount(const string& accountNumber) {
    auto it = accounts.find(accountNumber);
    if (it == accounts.end()) return nullptr;
    return it->second;
}

void Bank::listAllAccounts() {
    if (accounts.empty()) {
        cout << "No accounts found.\n";
        return;
    }
    cout << "\n--- All Accounts ---\n";
    cout << left << setw(15) << "AccountNo" << setw(15) << "Type"
         << setw(15) << "CustomerID" << "Balance\n";
    cout << string(70, '-') << endl;
    for (auto& p : accounts) {
        p.second->displayInfo();
    }
}

void Bank::listAccountsOfCustomer(const string& customerId) {
    Customer* c = findCustomer(customerId);
    if (!c) {
        cout << "Customer not found.\n";
        return;
    }
    cout << "\n--- Accounts for " << c->getName() << " (" << customerId << ") ---\n";
    bool found = false;
    for (auto& accNum : c->getAccountNumbers()) {
        auto acc = findAccount(accNum);
        if (acc) {
            acc->displayInfo();
            found = true;
        }
    }
    if (!found) cout << "No accounts linked.\n";
}

// ---------------- Transactions ----------------

bool Bank::deposit(const string& accountNumber, double amount) {
    auto acc = findAccount(accountNumber);
    if (!acc || !acc->getIsActive()) return false;
    if (!acc->deposit(amount)) return false;
    logTransaction(accountNumber, "DEPOSIT", amount, acc->getBalance(), "Cash deposit");
    return true;
}

bool Bank::withdraw(const string& accountNumber, double amount) {
    auto acc = findAccount(accountNumber);
    if (!acc) return false;
    if (!acc->withdraw(amount)) return false;
    logTransaction(accountNumber, "WITHDRAW", amount, acc->getBalance(), "Cash withdrawal");
    return true;
}

bool Bank::transfer(const string& fromAcc, const string& toAcc, double amount) {
    auto from = findAccount(fromAcc);
    auto to = findAccount(toAcc);
    if (!from || !to) return false;
    if (!from->getIsActive() || !to->getIsActive()) return false;
    if (!from->withdraw(amount)) return false; // uses respective account's withdraw rules
    to->deposit(amount);
    logTransaction(fromAcc, "TRANSFER_OUT", amount, from->getBalance(), "To " + toAcc);
    logTransaction(toAcc, "TRANSFER_IN", amount, to->getBalance(), "From " + fromAcc);
    return true;
}

void Bank::showTransactionHistory(const string& accountNumber) {
    cout << "\n--- Transaction History: " << accountNumber << " ---\n";
    cout << left << setw(10) << "TxnID" << setw(12) << "Type"
         << setw(16) << "Amount" << setw(20) << "Balance" << setw(20) << "Date/Time" << "Remarks\n";
    cout << string(90, '-') << endl;
    bool found = false;
    for (auto& t : transactions) {
        if (t.getAccountNumber() == accountNumber) {
            t.display();
            found = true;
        }
    }
    if (!found) cout << "No transactions yet.\n";
}

// ---------------- Admin Functions ----------------

void Bank::applyInterestToAllSavings() {
    int count = 0;
    for (auto& p : accounts) {
        auto acc = p.second;
        if (acc->getAccountType() == "Savings" && acc->getIsActive()) {
            double interest = acc->calculateInterest();
            if (interest > 0) {
                acc->deposit(interest);
                logTransaction(acc->getAccountNumber(), "INTEREST", interest,
                               acc->getBalance(), "Monthly interest credited");
                count++;
            }
        }
    }
    cout << "Interest applied to " << count << " savings account(s).\n";
}

void Bank::freezeAccount(const string& accountNumber) {
    auto acc = findAccount(accountNumber);
    if (acc) {
        acc->deactivate();
        cout << "Account " << accountNumber << " has been frozen.\n";
    } else {
        cout << "Account not found.\n";
    }
}

void Bank::unfreezeAccount(const string& accountNumber) {
    auto acc = findAccount(accountNumber);
    if (acc) {
        acc->activate();
        cout << "Account " << accountNumber << " has been unfrozen.\n";
    } else {
        cout << "Account not found.\n";
    }
}

void Bank::bankStatistics() {
    double totalBalance = 0;
    int savingsCount = 0, currentCount = 0, activeCount = 0, frozenCount = 0;

    for (auto& p : accounts) {
        auto acc = p.second;
        totalBalance += acc->getBalance();
        if (acc->getAccountType() == "Savings") savingsCount++;
        else currentCount++;
        if (acc->getIsActive()) activeCount++;
        else frozenCount++;
    }

    cout << "\n===== BANK STATISTICS =====\n";
    cout << "Total Customers      : " << customers.size() << endl;
    cout << "Total Accounts        : " << accounts.size() << endl;
    cout << "  - Savings Accounts  : " << savingsCount << endl;
    cout << "  - Current Accounts  : " << currentCount << endl;
    cout << "  - Active Accounts   : " << activeCount << endl;
    cout << "  - Frozen Accounts   : " << frozenCount << endl;
    cout << fixed << setprecision(2);
    cout << "Total Bank Balance    : Rs. " << totalBalance << endl;
    cout << "Total Transactions    : " << transactions.size() << endl;
    cout << "============================\n";
}

void Bank::listAllTransactions() {
    cout << "\n--- All Transactions (Bank-wide) ---\n";
    cout << left << setw(10) << "TxnID" << setw(12) << "Account" << setw(14) << "Type"
         << setw(14) << "Amount" << setw(18) << "Balance" << setw(20) << "Date/Time" << "Remarks\n";
    cout << string(105, '-') << endl;
    for (auto& t : transactions) {
        cout << left << setw(10) << t.getTransactionId() << setw(12) << t.getAccountNumber()
             << setw(14) << t.getType() << "Rs. " << setw(10) << fixed << setprecision(2) << t.getAmount()
             << "Rs. " << setw(14) << t.getBalanceAfter() << setw(20) << t.getTimestamp()
             << t.getRemarks() << endl;
    }
    if (transactions.empty()) cout << "No transactions recorded.\n";
}

// ---------------- Persistence ----------------

void Bank::saveAll() {
    // Save customers
    ofstream custFile(dataDir + "/customers.txt");
    for (auto& p : customers) {
        Customer& c = p.second;
        custFile << c.getCustomerId() << "|" << c.getName() << "|"
                  << c.getEmail() << "|" << c.getPhone() << "\n";
    }
    custFile.close();

    // Save accounts
    ofstream accFile(dataDir + "/accounts.txt");
    for (auto& p : accounts) {
        auto acc = p.second;
        double extra = 0;
        if (auto sav = dynamic_pointer_cast<SavingsAccount>(acc)) extra = sav->getInterestRate();
        else if (auto cur = dynamic_pointer_cast<CurrentAccount>(acc)) extra = cur->getOverdraftLimit();

        accFile << acc->getAccountNumber() << "|" << acc->getCustomerId() << "|"
                << acc->getAccountType() << "|" << acc->getBalance() << "|"
                << extra << "|" << (acc->getIsActive() ? "1" : "0") << "\n";
    }
    accFile.close();

    // Save transactions
    ofstream txnFile(dataDir + "/transactions.txt");
    for (auto& t : transactions) {
        txnFile << t.getTransactionId() << "|" << t.getAccountNumber() << "|"
                << t.getType() << "|" << t.getAmount() << "|" << t.getBalanceAfter()
                << "|" << t.getTimestamp() << "|" << t.getRemarks() << "\n";
    }
    txnFile.close();

    cout << "All data saved successfully to '" << dataDir << "/' directory.\n";
}

void Bank::loadAll() {
    // Load customers
    ifstream custFile(dataDir + "/customers.txt");
    string line;
    while (getline(custFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, name, email, phone;
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, email, '|');
        getline(ss, phone, '|');
        customers[id] = Customer(id, name, email, phone);

        int num = 0;
        try { num = stoi(id.substr(4)); } catch (...) {}
        if (num > customerCounter) customerCounter = num;
    }
    custFile.close();

    // Load accounts
    ifstream accFile(dataDir + "/accounts.txt");
    while (getline(accFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string accNum, custId, type, balStr, extraStr, activeStr;
        getline(ss, accNum, '|');
        getline(ss, custId, '|');
        getline(ss, type, '|');
        getline(ss, balStr, '|');
        getline(ss, extraStr, '|');
        getline(ss, activeStr, '|');

        double balance = stod(balStr);
        double extra = stod(extraStr);
        shared_ptr<Account> acc;
        if (type == "Savings") {
            acc = make_shared<SavingsAccount>(accNum, custId, balance, extra, 500.0);
        } else {
            acc = make_shared<CurrentAccount>(accNum, custId, balance, extra);
        }
        if (activeStr == "0") acc->deactivate();

        accounts[accNum] = acc;
        if (customers.find(custId) != customers.end()) {
            customers[custId].addAccount(accNum);
        }

        int num = 0;
        try { num = stoi(accNum.substr(3)); } catch (...) {}
        if (num > accountCounter) accountCounter = num;
    }
    accFile.close();

    // Load transactions
    ifstream txnFile(dataDir + "/transactions.txt");
    while (getline(txnFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, accNum, type, amtStr, balStr, timestamp, remarks;
        getline(ss, id, '|');
        getline(ss, accNum, '|');
        getline(ss, type, '|');
        getline(ss, amtStr, '|');
        getline(ss, balStr, '|');
        getline(ss, timestamp, '|');
        getline(ss, remarks, '|');

        transactions.push_back(Transaction(id, accNum, type, stod(amtStr),
                                            stod(balStr), timestamp, remarks));

        int num = 0;
        try { num = stoi(id.substr(3)); } catch (...) {}
        if (num > transactionCounter) transactionCounter = num;
    }
    txnFile.close();
}

// ==================== main.cpp content ====================
/*
 * ====================================================================
 *  CodeAlpha C++ Programming Internship - Task 4: Banking System
 * ====================================================================
 *  Features:
 *   - OOP: Abstraction, Inheritance, Polymorphism, Encapsulation
 *   - Two account types: Savings (interest, min balance) & Current (overdraft)
 *   - Deposit, Withdraw, Fund Transfer
 *   - Transaction history per account
 *   - File persistence (data survives program restarts)
 *   - Admin Panel: view all data, apply interest, freeze accounts, stats
 * ====================================================================
 */



const string ADMIN_USERNAME = "admin";
const string ADMIN_PASSWORD = "admin123";

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

double getValidAmount(const string& prompt) {
    double amt;
    while (true) {
        cout << prompt;
        cin >> amt;
        if (cin.fail() || amt < 0) {
            clearInput();
            cout << "Invalid amount. Try again.\n";
        } else {
            clearInput();
            return amt;
        }
    }
}

void printHeader(const string& title) {
    cout << "\n" << string(50, '=') << "\n";
    cout << "   " << title << "\n";
    cout << string(50, '=') << "\n";
}

void newCustomerFlow(Bank& bank) {
    printHeader("NEW CUSTOMER REGISTRATION");
    string name, email, phone;
    cin.ignore();
    cout << "Enter full name : ";
    getline(cin, name);
    cout << "Enter email     : ";
    getline(cin, email);
    cout << "Enter phone     : ";
    getline(cin, phone);

    string custId = bank.registerCustomer(name, email, phone);
    cout << "\nRegistration successful! Your Customer ID is: " << custId << "\n";
    cout << "(Please save this ID - you'll need it to log in)\n";

    char choice;
    cout << "\nOpen your first account now? (y/n): ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        cout << "Account type - 1) Savings  2) Current : ";
        int type;
        cin >> type;
        double initial = getValidAmount("Initial deposit amount: Rs. ");
        string accNum;
        if (type == 1) {
            accNum = bank.openAccount(custId, "Savings", initial, 4.0);
            cout << "Savings account created! Account No: " << accNum
                 << " (Interest: 4% p.a., Min balance: Rs. 500)\n";
        } else {
            accNum = bank.openAccount(custId, "Current", initial, 10000.0);
            cout << "Current account created! Account No: " << accNum
                 << " (Overdraft limit: Rs. 10000)\n";
        }
    }
    bank.saveAll();
}

void customerMenu(Bank& bank, const string& custId) {
    Customer* c = bank.findCustomer(custId);
    if (!c) {
        cout << "Customer ID not found.\n";
        return;
    }

    int choice;
    do {
        printHeader("Welcome, " + c->getName());
        cout << "1. View My Accounts\n";
        cout << "2. Open New Account\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Transfer Money\n";
        cout << "6. Transaction History\n";
        cout << "7. View Profile\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) { clearInput(); choice = -1; }

        switch (choice) {
            case 1:
                bank.listAccountsOfCustomer(custId);
                break;
            case 2: {
                cout << "Account type - 1) Savings  2) Current : ";
                int type; cin >> type;
                double initial = getValidAmount("Initial deposit amount: Rs. ");
                string accNum;
                if (type == 1) accNum = bank.openAccount(custId, "Savings", initial, 4.0);
                else accNum = bank.openAccount(custId, "Current", initial, 10000.0);
                cout << "Account created! Account No: " << accNum << "\n";
                break;
            }
            case 3: {
                string accNum;
                cout << "Enter account number: ";
                cin >> accNum;
                double amt = getValidAmount("Deposit amount: Rs. ");
                if (bank.deposit(accNum, amt)) cout << "Deposit successful!\n";
                else cout << "Deposit failed. Check account number.\n";
                break;
            }
            case 4: {
                string accNum;
                cout << "Enter account number: ";
                cin >> accNum;
                double amt = getValidAmount("Withdraw amount: Rs. ");
                if (bank.withdraw(accNum, amt)) cout << "Withdrawal successful!\n";
                else cout << "Withdrawal failed (insufficient balance / limit / frozen account).\n";
                break;
            }
            case 5: {
                string fromAcc, toAcc;
                cout << "From account: "; cin >> fromAcc;
                cout << "To account: "; cin >> toAcc;
                double amt = getValidAmount("Transfer amount: Rs. ");
                if (bank.transfer(fromAcc, toAcc, amt)) cout << "Transfer successful!\n";
                else cout << "Transfer failed. Check account numbers/balance.\n";
                break;
            }
            case 6: {
                string accNum;
                cout << "Enter account number: ";
                cin >> accNum;
                bank.showTransactionHistory(accNum);
                break;
            }
            case 7:
                cout << "\n";
                c->displayInfo();
                break;
            case 0:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
        bank.saveAll();
    } while (choice != 0);
}

void adminMenu(Bank& bank) {
    int choice;
    do {
        printHeader("ADMIN PANEL");
        cout << "1. View All Customers\n";
        cout << "2. View All Accounts\n";
        cout << "3. View All Transactions\n";
        cout << "4. Apply Monthly Interest (Savings)\n";
        cout << "5. Freeze an Account\n";
        cout << "6. Unfreeze an Account\n";
        cout << "7. Bank Statistics\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) { clearInput(); choice = -1; }

        switch (choice) {
            case 1: bank.listAllCustomers(); break;
            case 2: bank.listAllAccounts(); break;
            case 3: bank.listAllTransactions(); break;
            case 4: bank.applyInterestToAllSavings(); break;
            case 5: {
                string accNum;
                cout << "Enter account number to freeze: ";
                cin >> accNum;
                bank.freezeAccount(accNum);
                break;
            }
            case 6: {
                string accNum;
                cout << "Enter account number to unfreeze: ";
                cin >> accNum;
                bank.unfreezeAccount(accNum);
                break;
            }
            case 7: bank.bankStatistics(); break;
            case 0: cout << "Logging out of admin panel...\n"; break;
            default: cout << "Invalid choice.\n";
        }
        bank.saveAll();
    } while (choice != 0);
}

int main() {
    Bank bank("data");

    cout << "\n";
    cout << "  ____             _    _                _____           _                 \n";
    cout << " |  _ \\           | |  (_)              / ____|         | |                \n";
    cout << " | |_) | __ _ _ __ | | ___ _ __   __ _  | (___  _   _ ___| |_ ___ _ __ ___   \n";
    cout << " |  _ < / _` | '_ \\| |/ / | '_ \\ / _` |  \\___ \\| | | / __| __/ _ \\ '_ ` _ \\ \n";
    cout << " | |_) | (_| | | | |   <| | | | | (_| |  ____) | |_| \\__ \\ ||  __/ | | | | |\n";
    cout << " |____/ \\__,_|_| |_|_|\\_\\_|_| |_|\\__, | |_____/ \\__, |___/\\__\\___|_| |_| |_|\n";
    cout << "                                  __/ |          __/ |                       \n";
    cout << "                                 |___/          |___/    (CodeAlpha Project) \n";

    int mainChoice;
    do {
        printHeader("MAIN MENU");
        cout << "1. New Customer Registration\n";
        cout << "2. Existing Customer Login\n";
        cout << "3. Admin Panel\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> mainChoice;

        if (cin.fail()) { clearInput(); mainChoice = -1; }

        switch (mainChoice) {
            case 1:
                newCustomerFlow(bank);
                break;
            case 2: {
                string custId;
                cout << "Enter your Customer ID: ";
                cin >> custId;
                customerMenu(bank, custId);
                break;
            }
            case 3: {
                string user, pass;
                cout << "Admin Username: ";
                cin >> user;
                cout << "Admin Password: ";
                cin >> pass;
                if (user == ADMIN_USERNAME && pass == ADMIN_PASSWORD) {
                    adminMenu(bank);
                } else {
                    cout << "Invalid admin credentials.\n";
                }
                break;
            }
            case 0:
                cout << "Thank you for banking with us. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (mainChoice != 0);

    return 0;
}