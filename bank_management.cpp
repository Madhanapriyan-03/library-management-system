#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <limits>

using namespace std;

// ═══════════════════════════════════════════
//  CLASS: Account (OOP - Encapsulation)
// ═══════════════════════════════════════════
class Account {
private:
    int    accNumber;
    char   name[50];
    char   accType[20];   // "Savings" or "Current"
    float  balance;

public:
    // ── Constructors ──
    Account() {}
    Account(int no, const char* n, const char* type, float bal) {
        accNumber = no;
        strncpy(name, n, 49);       name[49] = '\0';
        strncpy(accType, type, 19); accType[19] = '\0';
        balance = bal;
    }

    // ── Getters ──
    int   getAccNumber() const { return accNumber; }
    float getBalance()   const { return balance; }
    const char* getName()    const { return name; }
    const char* getAccType() const { return accType; }

    // ── Banking Operations ──
    bool deposit(float amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    bool withdraw(float amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    // ── Display ──
    void display() const {
        cout << "  +------------------------------------+\n";
        cout << "  | Acc No     : " << left << setw(22) << accNumber  << "|\n";
        cout << "  | Name       : " << left << setw(22) << name       << "|\n";
        cout << "  | Type       : " << left << setw(22) << accType    << "|\n";
        cout << "  | Balance    : Rs." << left << setw(19) << fixed << setprecision(2) << balance << "|\n";
        cout << "  +------------------------------------+\n";
    }
};

// ═══════════════════════════════════════════
//  CLASS: Bank (OOP - Abstraction)
// ═══════════════════════════════════════════
class Bank {
private:
    const char* FILE_NAME = "accounts.dat";

    bool accExists(int accNo) {
        ifstream fin(FILE_NAME, ios::binary);
        if (!fin) return false;
        Account a;
        while (fin.read((char*)&a, sizeof(Account)))
            if (a.getAccNumber() == accNo) { fin.close(); return true; }
        fin.close();
        return false;
    }

    void clearInput() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:

    // ── 1. CREATE ACCOUNT ──
    void createAccount() {
        int accNo;
        char name[50], type[20];
        float bal;

        cout << "\n  -- Create New Account --\n";
        cout << "  Account Number : "; cin >> accNo;
        if (accExists(accNo)) {
            cout << "  [!] Account already exists!\n"; return;
        }
        clearInput();
        cout << "  Customer Name  : "; cin.getline(name, 50);
        cout << "  Account Type\n";
        cout << "  1. Savings  2. Current\n";
        cout << "  Choice: ";
        int ch; cin >> ch;
        strcpy(type, ch == 2 ? "Current" : "Savings");
        cout << "  Initial Deposit: Rs."; cin >> bal;
        if (bal < 0) { cout << "  [!] Invalid amount.\n"; return; }

        Account a(accNo, name, type, bal);
        ofstream fout(FILE_NAME, ios::binary | ios::app);
        fout.write((char*)&a, sizeof(Account));
        fout.close();
        cout << "  [OK] Account created successfully!\n";
    }

    // ── 2. DEPOSIT ──
    void deposit() {
        int accNo; float amount;
        cout << "\n  -- Deposit --\n";
        cout << "  Account Number : "; cin >> accNo;

        fstream file(FILE_NAME, ios::binary | ios::in | ios::out);
        if (!file) { cout << "  [!] No records found.\n"; return; }

        Account a; bool found = false;
        while (file.read((char*)&a, sizeof(Account))) {
            if (a.getAccNumber() == accNo) {
                found = true;
                cout << "  Current Balance: Rs." << fixed << setprecision(2) << a.getBalance() << "\n";
                cout << "  Deposit Amount : Rs."; cin >> amount;
                if (a.deposit(amount)) {
                    file.seekp(-(long)sizeof(Account), ios::cur);
                    file.write((char*)&a, sizeof(Account));
                    cout << "  [OK] Deposited! New Balance: Rs." << fixed << setprecision(2) << a.getBalance() << "\n";
                } else cout << "  [!] Invalid amount.\n";
                break;
            }
        }
        file.close();
        if (!found) cout << "  [!] Account not found.\n";
    }

    // ── 3. WITHDRAW ──
    void withdraw() {
        int accNo; float amount;
        cout << "\n  -- Withdrawal --\n";
        cout << "  Account Number : "; cin >> accNo;

        fstream file(FILE_NAME, ios::binary | ios::in | ios::out);
        if (!file) { cout << "  [!] No records found.\n"; return; }

        Account a; bool found = false;
        while (file.read((char*)&a, sizeof(Account))) {
            if (a.getAccNumber() == accNo) {
                found = true;
                cout << "  Current Balance: Rs." << fixed << setprecision(2) << a.getBalance() << "\n";
                cout << "  Withdraw Amount: Rs."; cin >> amount;
                if (a.withdraw(amount)) {
                    file.seekp(-(long)sizeof(Account), ios::cur);
                    file.write((char*)&a, sizeof(Account));
                    cout << "  [OK] Withdrawn! New Balance: Rs." << fixed << setprecision(2) << a.getBalance() << "\n";
                } else cout << "  [!] Insufficient balance or invalid amount.\n";
                break;
            }
        }
        file.close();
        if (!found) cout << "  [!] Account not found.\n";
    }

    // ── 4. BALANCE CHECK ──
    void checkBalance() {
        int accNo;
        cout << "\n  -- Balance Inquiry --\n";
        cout << "  Account Number : "; cin >> accNo;

        ifstream fin(FILE_NAME, ios::binary);
        if (!fin) { cout << "  [!] No records found.\n"; return; }

        Account a; bool found = false;
        while (fin.read((char*)&a, sizeof(Account))) {
            if (a.getAccNumber() == accNo) {
                found = true;
                cout << "\n  -- Account Details --\n";
                a.display();
                break;
            }
        }
        fin.close();
        if (!found) cout << "  [!] Account not found.\n";
    }

    // ── 5. DISPLAY ALL ──
    void displayAll() {
        ifstream fin(FILE_NAME, ios::binary);
        if (!fin) { cout << "  [!] No records found.\n"; return; }

        Account a; int count = 0;
        cout << "\n  -- All Accounts --\n";
        while (fin.read((char*)&a, sizeof(Account))) {
            a.display(); count++;
        }
        fin.close();
        if (count == 0) cout << "  [!] No accounts in database.\n";
        else cout << "  Total accounts: " << count << "\n";
    }

    // ── 6. DELETE ACCOUNT ──
    void deleteAccount() {
        int accNo;
        cout << "\n  -- Delete Account --\n";
        cout << "  Account Number : "; cin >> accNo;

        ifstream fin(FILE_NAME, ios::binary);
        if (!fin) { cout << "  [!] No records found.\n"; return; }

        ofstream fout("temp.dat", ios::binary);
        Account a; bool found = false;
        while (fin.read((char*)&a, sizeof(Account))) {
            if (a.getAccNumber() == accNo) {
                found = true;
                cout << "  [OK] Account " << accNo << " deleted.\n";
            } else fout.write((char*)&a, sizeof(Account));
        }
        fin.close(); fout.close();
        remove(FILE_NAME); rename("temp.dat", FILE_NAME);
        if (!found) cout << "  [!] Account not found.\n";
    }
};

// ═══════════════════════════════════════════
//  BANNER & MENU
// ═══════════════════════════════════════════
void showBanner() {
    cout << "\n";
    cout << "  +============================================+\n";
    cout << "  |       BANK MANAGEMENT APPLICATION         |\n";
    cout << "  |            Secure Banking v1.0            |\n";
    cout << "  +============================================+\n";
}

void showMenu() {
    cout << "\n";
    cout << "  +-------------------------------+\n";
    cout << "  |          MAIN MENU            |\n";
    cout << "  |-------------------------------|\n";
    cout << "  |  1. Create Account            |\n";
    cout << "  |  2. Deposit                   |\n";
    cout << "  |  3. Withdraw                  |\n";
    cout << "  |  4. Balance Inquiry           |\n";
    cout << "  |  5. Display All Accounts      |\n";
    cout << "  |  6. Delete Account            |\n";
    cout << "  |  7. Exit                      |\n";
    cout << "  +-------------------------------+\n";
    cout << "  Enter choice: ";
}

// ═══════════════════════════════════════════
//  MAIN
// ═══════════════════════════════════════════
int main() {
    Bank bank;
    showBanner();

    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.deposit();       break;
            case 3: bank.withdraw();      break;
            case 4: bank.checkBalance();  break;
            case 5: bank.displayAll();    break;
            case 6: bank.deleteAccount(); break;
            case 7: cout << "\n  Thank you for banking with us!\n\n"; break;
            default: cout << "  [!] Invalid choice.\n";
        }
    } while (choice != 7);

    return 0;
}
