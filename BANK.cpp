/*
 * ============================================================
 *   Case Study 103: ATM Simulation System (C++)
 *   B.Tech CSE 2025-29 | Semester II
 *   ITM Skills University
 * ============================================================
 *
 *   Features:
 *     - 4-digit PIN authentication with 3 attempt limit
 *     - Check Balance
 *     - Deposit Money (with validation)
 *     - Withdraw Money (with balance & limit checks)
 *     - Transaction history log
 *     - Multiple transactions per session
 *     - Clean menu-driven interface
 *
 * ============================================================
 */

#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// ─────────────────── Constants ───────────────────
const int CORRECT_PIN = 1234;
const int MAX_PIN_ATTEMPTS = 3;
const double INITIAL_BALANCE = 5000.00;
const double MAX_WITHDRAWAL = 25000.00;
const double MIN_DEPOSIT = 100.00;
const int MAX_TRANSACTIONS = 50;

// ─────────────────── Transaction Record ───────────────────
struct Transaction {
  string type; // "Deposit" or "Withdrawal"
  double amount;
  double balanceAfter;
};

// ─────────────────── Global State ───────────────────
double balance = INITIAL_BALANCE;
Transaction history[MAX_TRANSACTIONS];
int transactionCount = 0;

// ─────────────────── Utility Functions ───────────────────

void clearScreen() {
  // Works on most terminals (macOS / Linux / Windows 10+)
  cout << "\033[2J\033[1;1H";
}

void printLine(char ch = '=', int width = 50) {
  for (int i = 0; i < width; i++)
    cout << ch;
  cout << endl;
}

void printCentered(const string &text, int width = 50) {
  int padding = (width - (int)text.length()) / 2;
  if (padding < 0)
    padding = 0;
  for (int i = 0; i < padding; i++)
    cout << " ";
  cout << text << endl;
}

void printHeader() {
  cout << endl;
  printLine('=');
  printCentered("*** ATM SIMULATION SYSTEM ***");
  
  printLine('=');
  cout << endl;
}

void pressEnterToContinue() {
  cout << "\n  Press Enter to continue...";
  cin.ignore();
  cin.get();
}

void addTransaction(const string &type, double amount) {
  if (transactionCount < MAX_TRANSACTIONS) {
    history[transactionCount].type = type;
    history[transactionCount].amount = amount;
    history[transactionCount].balanceAfter = balance;
    transactionCount++;
  }
}

// ─────────────────── PIN Authentication ───────────────────

bool authenticateUser() {
  int pin;
  int attempts = 0;

  clearScreen();
  printHeader();

  cout << "  Welcome! Please authenticate to proceed.\n\n";

  while (attempts < MAX_PIN_ATTEMPTS) {
    cout << "  Enter 4-digit PIN: ";
    cin >> pin;

    if (cin.fail()) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "  [!] Invalid input. Please enter numbers only.\n\n";
      attempts++;
      continue;
    }

    if (pin == CORRECT_PIN) {
      cout << "\n  ✓ Login Successful!\n";
      return true;
    } else {
      attempts++;
      int remaining = MAX_PIN_ATTEMPTS - attempts;
      if (remaining > 0) {
        cout << "  [!] Incorrect PIN. " << remaining
             << " attempt(s) remaining.\n\n";
      } else {
        cout << "\n  [X] Too many failed attempts.\n";
        cout << "  Your account has been locked for security.\n";
      }
    }
  }

  return false;
}

// ─────────────────── Check Balance ───────────────────

void checkBalance() {
  clearScreen();
  printHeader();
  printLine('-');
  printCentered("BALANCE INQUIRY");
  printLine('-');
  cout << endl;
  cout << fixed << setprecision(2);
  cout << "  Current Balance: Rs. " << balance << endl;
  cout << endl;
  printLine('-');
  pressEnterToContinue();
}

// ─────────────────── Deposit Money ───────────────────

void depositMoney() {
  double amount;

  clearScreen();
  printHeader();
  printLine('-');
  printCentered("DEPOSIT MONEY");
  printLine('-');
  cout << endl;
  cout << fixed << setprecision(2);
  cout << "  Current Balance : Rs. " << balance << endl;
  cout << "  Minimum Deposit : Rs. " << MIN_DEPOSIT << endl;
  cout << endl;

  cout << "  Enter deposit amount: Rs. ";
  cin >> amount;

  if (cin.fail()) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\n  [!] Invalid input. Please enter a valid number.\n";
    pressEnterToContinue();
    return;
  }

  if (amount < MIN_DEPOSIT) {
    cout << "\n  [!] Minimum deposit amount is Rs. " << MIN_DEPOSIT << "\n";
    pressEnterToContinue();
    return;
  }

  balance += amount;
  addTransaction("Deposit", amount);

  cout << "\n  ✓ Deposit Successful!\n";
  cout << "  Amount Deposited : Rs. " << amount << endl;
  cout << "  Updated Balance  : Rs. " << balance << endl;
  cout << endl;
  printLine('-');
  pressEnterToContinue();
}

// ─────────────────── Withdraw Money ───────────────────

void withdrawMoney() {
  double amount;

  clearScreen();
  printHeader();
  printLine('-');
  printCentered("WITHDRAW MONEY");
  printLine('-');
  cout << endl;
  cout << fixed << setprecision(2);
  cout << "  Current Balance     : Rs. " << balance << endl;
  cout << "  Max per Withdrawal  : Rs. " << MAX_WITHDRAWAL << endl;
  cout << endl;

  cout << "  Enter withdrawal amount: Rs. ";
  cin >> amount;

  if (cin.fail()) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\n  [!] Invalid input. Please enter a valid number.\n";
    pressEnterToContinue();
    return;
  }

  if (amount <= 0) {
    cout << "\n  [!] Amount must be greater than zero.\n";
    pressEnterToContinue();
    return;
  }

  if (amount > MAX_WITHDRAWAL) {
    cout << "\n  [!] Cannot withdraw more than Rs. " << MAX_WITHDRAWAL
         << " in a single transaction.\n";
    pressEnterToContinue();
    return;
  }

  if (amount > balance) {
    cout << "\n  [!] Insufficient balance.\n";
    cout << "  Available Balance: Rs. " << balance << endl;
    pressEnterToContinue();
    return;
  }

  balance -= amount;
  addTransaction("Withdrawal", amount);

  cout << "\n  ✓ Withdrawal Successful!\n";
  cout << "  Amount Withdrawn : Rs. " << amount << endl;
  cout << "  Current Balance  : Rs. " << balance << endl;
  cout << endl;
  printLine('-');
  pressEnterToContinue();
}

// ─────────────────── Transaction History ───────────────────

void viewTransactionHistory() {
  clearScreen();
  printHeader();
  printLine('-');
  printCentered("TRANSACTION HISTORY");
  printLine('-');
  cout << endl;

  if (transactionCount == 0) {
    cout << "  No transactions yet.\n";
  } else {
    cout << fixed << setprecision(2);
    cout << "  " << left << setw(5) << "No." << setw(14) << "Type" << setw(15)
         << "Amount" << setw(16) << "Balance After" << endl;
    cout << "  ";
    printLine('-', 48);

    for (int i = 0; i < transactionCount; i++) {
      cout << "  " << left << setw(5) << (i + 1) << setw(14) << history[i].type
           << "Rs. " << right << setw(10) << history[i].amount << "  Rs. "
           << right << setw(10) << history[i].balanceAfter << endl;
    }
  }

  cout << endl;
  printLine('-');
  pressEnterToContinue();
}

// ─────────────────── Main Menu ───────────────────

void showMenu() {
  int choice;

  while (true) {
    clearScreen();
    printHeader();

    // ── Quick Account Summary ──
    cout << fixed << setprecision(2);
    cout << "  Welcome, User!" << endl;
    cout << "  Available Balance: Rs. " << balance << endl;
    cout << endl;

    // ── Menu Box ──
    cout << "  ╔══════════════════════════════════════╗" << endl;
    cout << "  ║          A T M   M A I N   M E N U   ║" << endl;
    cout << "  ╠══════════════════════════════════════╣" << endl;
    cout << "  ║                                      ║" << endl;
    cout << "  ║   ACCOUNT SERVICES                   ║" << endl;
    cout << "  ║   ────────────────                   ║" << endl;
    cout << "  ║   [1]  Check Balance                 ║" << endl;
    cout << "  ║   [2]  Deposit Money                 ║" << endl;
    cout << "  ║   [3]  Withdraw Money                ║" << endl;
    cout << "  ║   [4]  Transaction History           ║" << endl;
    cout << "  ║   [5]  Exit                          ║" << endl;
    cout << "  ╚══════════════════════════════════════╝" << endl;
    cout << endl;
    cout << "  ┌────────────────────────────────────┐" << endl;
    cout << "  │  Enter your choice (1-5): ";
    cin >> choice;
    cout << "  └────────────────────────────────────┘" << endl;

    if (cin.fail()) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "\n  [!] Invalid input. Please enter a number.\n";
      pressEnterToContinue();
      continue;
    }

    switch (choice) {
    case 1:
      checkBalance();
      break;
    case 2:
      depositMoney();
      break;
    case 3:
      withdrawMoney();
      break;
    case 4:
      viewTransactionHistory();
      break;
    case 5:
      clearScreen();
      printHeader();
      cout << endl;
      printLine('=');
      printCentered("Thank you for using our ATM!");
      printCentered("Have a great day.");
      printLine('=');
      cout << endl;
      return;
    default:
      cout << "\n  [!] Invalid choice. Please select 1-5.\n";
      pressEnterToContinue();
      break;
    }
  }
}

// ─────────────────── Main Entry Point ───────────────────

int main() {
  if (authenticateUser()) {
    showMenu();
  } else {
    cout << "\n  Please contact your bank for assistance.\n";
    printLine('=');
  }

  return 0;
}
