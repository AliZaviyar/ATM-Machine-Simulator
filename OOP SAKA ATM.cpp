#include <iostream>
#include <conio.h>
#include <iomanip>
#include <windows.h>
#include <vector>
#include <map>
using namespace std;

// Constants
const int MAX_CUSTOMERS = 4;
const int MAX_TRANSACTIONS = 100;
const int BASIC_LIMIT = 250000;
const int PREMIUM_LIMIT = 500000;

// Colors
const int BLUE = 1;
const int GREEN = 2;
const int CYAN = 3;
const int RED = 4;
const int PURPLE = 5;
const int YELLOW = 6;
const int WHITE = 7;
const int GRAY = 8;
const int BRIGHT_BLUE = 9;
const int BRIGHT_GREEN = 10;
const int BRIGHT_CYAN = 11;
const int BRIGHT_RED = 12;
const int BRIGHT_PURPLE = 13;
const int BRIGHT_YELLOW = 14;
const int BRIGHT_WHITE = 15;

// Structure for Transaction
struct Transaction {
    string date;
    string type;
    float amount;
    string details;
};

// Structure for Bill
struct Bill {
    string type;
    string category;
    float amount;
};

// Function to set console color
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

// Function to display centered text
void centerText(const string &text, int width = 60) {
    int padding = (width - text.length()) / 2;
    if (padding < 0) padding = 0;
    cout << string(padding, ' ') << text << endl;
}

// Function to display header
void displayHeader() {
    setColor(BRIGHT_CYAN);
    cout << "============================================================\n";
    centerText("SAKA ATM");
    cout << "============================================================\n";
    setColor(WHITE);
}

// Function to display ATM welcome screen
void displayWelcomeScreen() {
    system("cls");
    setColor(BRIGHT_BLUE);
    cout << "************************************************************\n";
    centerText("WELCOME TO");
    setColor(BRIGHT_YELLOW);
    centerText("SAKA ATM SERVICES");
    setColor(BRIGHT_BLUE);
    cout << "************************************************************\n\n";
    
    setColor(BRIGHT_WHITE);
    centerText("Please insert your card or select cardless transaction");
    cout << "\n\n";
    
    setColor(GRAY);
    centerText("For customer service, please call 0800-SAKA-ATM");
    setColor(WHITE);
}

// Base Account Class
class Account {
protected:
    string name;
    string cardNumber;
    int pin;
    float balance;
    bool isPremium;
    float dailyLimit;
    float usedLimit;
    Transaction transactions[MAX_TRANSACTIONS];
    int transactionCount;
    
public:
    Account(string n, string cn, int p, float b, bool premium) {
        name = n;
        cardNumber = cn;
        pin = p;
        balance = b;
        isPremium = premium;
        dailyLimit = premium ? PREMIUM_LIMIT : BASIC_LIMIT;
        usedLimit = 0;
        transactionCount = 0;
    }
    
    virtual ~Account() {}
    
    string getName() { return name; }
    string getCardNumber() { return cardNumber; }
    int getPin() { return pin; }
    float getBalance() { return balance; }
    bool getIsPremium() { return isPremium; }
    
    void addTransaction(string t, float a, string d = "") {
        if (transactionCount < MAX_TRANSACTIONS) {
            time_t now = time(0);
            tm *ltm = localtime(&now);
            string date = to_string(ltm->tm_mday) + "/" + to_string(1 + ltm->tm_mon) + "/" + to_string(1900 + ltm->tm_year);
            
            transactions[transactionCount].date = date;
            transactions[transactionCount].type = t;
            transactions[transactionCount].amount = a;
            transactions[transactionCount].details = d;
            transactionCount++;
        }
    }
    
    void showTransactions() {
        setColor(BRIGHT_WHITE);
        cout << "\nTransaction History:\n";
        cout << "Date       | Type        | Amount   | Details\n";
        cout << "-----------+-------------+----------+----------------\n";
        setColor(WHITE);
        
        for (int i = 0; i < transactionCount; i++) {
            cout << left << setw(10) << transactions[i].date << " | " 
                 << setw(11) << transactions[i].type << " | " 
                 << setw(8) << transactions[i].amount << " | "
                 << transactions[i].details << endl;
        }
    }
    
    bool withdraw(float amount) {
        if (amount > balance) {
            setColor(BRIGHT_RED);
            cout << "Insufficient balance!\n";
            setColor(WHITE);
            return false;
        }
        if (usedLimit + amount > dailyLimit) {
            setColor(BRIGHT_RED);
            cout << "Daily limit exceeded!\n";
            setColor(WHITE);
            return false;
        }
        
        balance -= amount;
        usedLimit += amount;
        addTransaction("Withdrawal", amount);
        setColor(BRIGHT_GREEN);
        cout << "Withdrawal successful. New balance: " << balance << endl;
        setColor(WHITE);
        return true;
    }
    
    void deposit(float amount) {
        balance += amount;
        addTransaction("Deposit", amount);
        setColor(BRIGHT_GREEN);
        cout << "Deposit successful. New balance: " << balance << endl;
        setColor(WHITE);
    }
    
    bool transfer(Account* recipient, float amount) {
        if (amount > balance) {
            setColor(BRIGHT_RED);
            cout << "Insufficient balance for transfer!\n";
            setColor(WHITE);
            return false;
        }
        
        balance -= amount;
        recipient->balance += amount;
        
        addTransaction("Transfer Out", amount, "To: " + recipient->getName());
        recipient->addTransaction("Transfer In", amount, "From: " + name);
        
        setColor(BRIGHT_GREEN);
        cout << "Transfer successful. New balance: " << balance << endl;
        setColor(WHITE);
        return true;
    }
    
    bool payBill(string billType, string category, float amount) {
        if (amount > balance) {
            setColor(BRIGHT_RED);
            cout << "Insufficient balance to pay bill!\n";
            setColor(WHITE);
            return false;
        }
        
        balance -= amount;
        addTransaction("Bill Payment", amount, billType + " - " + category);
        
        setColor(BRIGHT_GREEN);
        cout << "Bill payment successful. New balance: " << balance << endl;
        setColor(WHITE);
        return true;
    }
    
    void changePin(int newPin) {
        pin = newPin;
        setColor(BRIGHT_GREEN);
        cout << "PIN changed successfully!\n";
        setColor(WHITE);
    }
    
    void resetDailyLimit() {
        usedLimit = 0;
    }
};

// ATM Class
class ATM {
private:
    Account* customers[MAX_CUSTOMERS];
    float availableCash;
    int rollSlips;
    string ownerName;
    int ownerPin;
    
    vector<string> billTypes;
    vector<vector<string>> billCategories;
    
    map<string, float> exchangeRates;
    
    // Friend function for owner access
    friend void ownerMenu(ATM& atm);
    
public:
    ATM() {
        ownerName = "Abdullah";
        ownerPin = 5808;
        availableCash = 1000000;
        rollSlips = 500;
        
        // Initialize exchange rates
        exchangeRates["USD"] = 280.0;
        exchangeRates["EUR"] = 300.0;
        exchangeRates["GBP"] = 350.0;
        exchangeRates["AED"] = 76.0;
        exchangeRates["SAR"] = 74.0;
        
        // Initialize bill types and categories
        billTypes = {"Electricity", "Gas", "Water", "Internet", "Mobile", "Education", "Installments"};
        billCategories.resize(billTypes.size());
        billCategories[0] = {"K-Electric", "LESCO", "IESCO"};
        billCategories[1] = {"SSGC", "SNGPL"};
        billCategories[2] = {"KW&SB", "WASA"};
        billCategories[3] = {"PTCL", "StormFiber", "Optix"};
        billCategories[4] = {"Jazz", "Telenor", "Zong", "Ufone"};
        billCategories[5] = {"University Fee", "School Fee", "College Fee"};
        billCategories[6] = {"Car Loan", "Home Loan", "Personal Loan"};
        
        // Initialize customers
        customers[0] = new Account("Samiullah", "1234567890123", 1234, 50000, true);
        customers[1] = new Account("Komail", "2345678901234", 2345, 75000, true);
        customers[2] = new Account("Abdullah", "3456789012345", 3456, 30000, false);
        customers[3] = new Account("Ali", "4567890123456", 4567, 40000, false);
    }
    
    ~ATM() {
        for (int i = 0; i < MAX_CUSTOMERS; i++) {
            delete customers[i];
        }
    }
    
    void displayPinScreen(string& enteredPin) {
        system("cls");
        setColor(BRIGHT_BLUE);
        cout << "============================================================\n";
        centerText("SAKA ATM - PIN ENTRY");
        cout << "============================================================\n\n";
        
        setColor(BRIGHT_WHITE);
        centerText("Please enter your 4-digit PIN");
        
        cout << "\n\n";
        centerText(string(enteredPin.size(), '*'));
        cout << "\n\n";
        
        setColor(BRIGHT_YELLOW);
        cout << "     +-----+-----+-----+\n";
        cout << "     |  1  |  2  |  3  |\n";
        cout << "     +-----+-----+-----+\n";
        cout << "     |  4  |  5  |  6  |\n";
        cout << "     +-----+-----+-----+\n";
        cout << "     |  7  |  8  |  9  |\n";
        cout << "     +-----+-----+-----+\n";
        cout << "     |     |  0  |     |\n";
        cout << "     +-----+-----+-----+\n";
        
        setColor(GRAY);
        cout << "\nPress ENTER when done, BACKSPACE to correct\n";
        setColor(WHITE);
    }
    
    string getPin() {
        string pin;
        char ch;
        while (true) {
            displayPinScreen(pin);
            ch = _getch();
            
            if (ch == 13) {
                if (pin.length() == 4) {
                    return pin;
                } else {
                    setColor(BRIGHT_RED);
                    centerText("PIN must be 4 digits");
                    Sleep(1000);
                    setColor(WHITE);
                }
            } else if (ch == 8) {
                if (!pin.empty()) {
                    pin.pop_back();
                }
            } else if (isdigit(ch)) {
                if (pin.length() < 4) {
                    pin.push_back(ch);
                }
            }
        }
    }
    
    Account* authenticateCustomer() {
        system("cls");
        displayHeader();
        
        setColor(BRIGHT_WHITE);
        centerText("SELECT TRANSACTION METHOD");
        cout << "\n";
        
        cout << "     1. Tap Card (Press Initial)\n";
        cout << "     2. Cardless Transaction\n";
        cout << "     3. Insert Card\n";
        cout << "     0. Cancel\n\n";
        
        cout << "     Enter choice: ";
        
        int choice;
        cin >> choice;
        
        if (choice == 1) {
            system("cls");
            displayHeader();
            setColor(BRIGHT_WHITE);
            centerText("TAP CARD TRANSACTION");
            cout << "\nEnter initial (A/B/S/K): ";
            
            char initial;
            cin >> initial;
            initial = toupper(initial);
            
            for (int i = 0; i < MAX_CUSTOMERS; i++) {
                if ((initial == 'A' && customers[i]->getName() == "Ali") ||
                    (initial == 'B' && customers[i]->getName() == "Abdullah") ||
                    (initial == 'S' && customers[i]->getName() == "Samiullah") ||
                    (initial == 'K' && customers[i]->getName() == "Komail")) {
                    return customers[i];
                }
            }
        } else if (choice == 2 || choice == 3) {
            system("cls");
            displayHeader();
            setColor(BRIGHT_WHITE);
            
            if (choice == 2) {
                centerText("CARDLESS TRANSACTION");
            } else {
                centerText("CARD TRANSACTION");
            }
            
            cout << "\nEnter 13-digit card number: ";
            string cardNumber;
            cin >> cardNumber;
            
            if (cardNumber.length() != 13) {
                setColor(BRIGHT_RED);
                cout << "\nInvalid card number length!\n";
                setColor(WHITE);
                Sleep(1500);
                return nullptr;
            }
            
            string pinStr = getPin();
            int pin = stoi(pinStr);
            
            for (int i = 0; i < MAX_CUSTOMERS; i++) {
                if (customers[i]->getCardNumber() == cardNumber && customers[i]->getPin() == pin) {
                    return customers[i];
                }
            }
        } else if (choice == 0) {
            return nullptr;
        }
        
        setColor(BRIGHT_RED);
        cout << "\nAuthentication failed!\n";
        setColor(WHITE);
        Sleep(1500);
        return nullptr;
    }
    
    void displayCustomerService() {
        while (true) {
            system("cls");
            displayHeader();
            setColor(BRIGHT_WHITE);
            centerText("CUSTOMER SERVICE");
            cout << "\n";
            
            setColor(BRIGHT_CYAN);
            cout << "     Frequently Asked Questions:\n\n";
            cout << "     1. How do I reset my PIN?\n";
            cout << "     2. What should I do if my card is lost/stolen?\n";
            cout << "     3. How can I increase my withdrawal limit?\n";
            cout << "     4. What are the fees for international transfers?\n";
            cout << "     5. How do I register for online banking?\n";
            cout << "     6. Contact Information\n";
            cout << "     0. Back to Main Menu\n\n";
            
            cout << "     Select question: ";
            int choice;
            cin >> choice;
            
            system("cls");
            displayHeader();
            setColor(BRIGHT_WHITE);
            centerText("CUSTOMER SERVICE");
            cout << "\n";
            
            switch (choice) {
                case 1:
                    setColor(BRIGHT_YELLOW);
                    cout << "     How do I reset my PIN?\n\n";
                    setColor(WHITE);
                    cout << "     You can reset your PIN at any SAKA ATM:\n";
                    cout << "     1. Select 'Change PIN' from the main menu\n";
                    cout << "     2. Enter your current PIN\n";
                    cout << "     3. Enter your new PIN twice to confirm\n";
                    cout << "     4. Your PIN will be changed immediately\n";
                    cout << "     If you've forgotten your PIN, please visit a branch with your ID.\n";
                    break;
                    
                case 2:
                    setColor(BRIGHT_YELLOW);
                    cout << "     What should I do if my card is lost/stolen?\n\n";
                    setColor(WHITE);
                    cout << "     If your card is lost or stolen:\n";
                    cout << "     1. Call our 24/7 hotline immediately: 0800-SAKA-LOST (0800-7252-5678)\n";
                    cout << "     2. Your card will be blocked to prevent unauthorized use\n";
                    cout << "     3. Visit any branch to request a replacement card\n";
                    cout << "     4. Replacement fee: 500 PKR (waived for premium customers)\n";
                    break;
                    
                case 3:
                    setColor(BRIGHT_YELLOW);
                    cout << "     How can I increase my withdrawal limit?\n\n";
                    setColor(WHITE);
                    cout << "     Withdrawal limits:\n";
                    cout << "     - Basic accounts: 250,000 PKR daily limit\n";
                    cout << "     - Premium accounts: 500,000 PKR daily limit\n\n";
                    cout << "     To increase your limit:\n";
                    cout << "     1. Upgrade to a premium account (visit any branch)\n";
                    cout << "     2. For temporary increases, call customer service\n";
                    cout << "     3. Business accounts have higher default limits\n";
                    break;
                    
                case 4:
                    setColor(BRIGHT_YELLOW);
                    cout << "     What are the fees for international transfers?\n\n";
                    setColor(WHITE);
                    cout << "     International transfer fees:\n";
                    cout << "     - Fixed fee: 2,000 PKR per transfer\n";
                    cout << "     - Exchange rate margin: 1.5%\n";
                    cout << "     - Processing time: 1-3 business days\n";
                    cout << "     - Minimum transfer: 50 USD equivalent\n";
                    cout << "     - Maximum transfer: 5,000 USD equivalent per day\n";
                    break;
                    
                case 5:
                    setColor(BRIGHT_YELLOW);
                    cout << "     How do I register for online banking?\n\n";
                    setColor(WHITE);
                    cout << "     To register for online banking:\n";
                    cout << "     1. Visit our website: www.sakabank.com/register\n";
                    cout << "     2. Enter your account number and card details\n";
                    cout << "     3. Create a username and password\n";
                    cout << "     4. Verify your identity via SMS code\n";
                    cout << "     5. You'll receive an activation code within 24 hours\n";
                    cout << "     Mobile app also available on App Store and Google Play\n";
                    break;
                    
                case 6:
                    setColor(BRIGHT_YELLOW);
                    cout << "     Contact Information\n\n";
                    setColor(WHITE);
                    cout << "     SAKA Bank Customer Service:\n";
                    cout << "     Phone: 0800-SAKA-ATM (0800-7252-286)\n";
                    cout << "     Email: support@sakaatm.com\n";
                    cout << "     Branch: 123 Main Street, Karachi\n";
                    cout << "     Hours: 24/7 ATM services\n";
                    cout << "            Branch hours: 9AM-5PM Mon-Fri\n\n";
                    cout << "     For lost/stolen cards: 0800-SAKA-LOST\n";
                    break;
                    
                case 0:
                    return;
                    
                default:
                    setColor(BRIGHT_RED);
                    cout << "Invalid selection!\n";
                    setColor(WHITE);
                    Sleep(1000);
                    continue;
            }
            
            cout << "\n";
            system("pause");
        }
    }
    
    void payBillsMenu(Account* account) {
        while (true) {
            system("cls");
            displayHeader();
            setColor(BRIGHT_WHITE);
            centerText("PAY BILLS");
            cout << "\n";
            
            for (int i = 0; i < billTypes.size(); i++) {
                cout << "     " << i+1 << ". " << billTypes[i] << "\n";
            }
            cout << "     0. Back to Main Menu\n\n";
            
            cout << "     Select bill type: ";
            int choice;
            cin >> choice;
            
            if (choice == 0) return;
            if (choice < 1 || choice > billTypes.size()) {
                setColor(BRIGHT_RED);
                cout << "\nInvalid selection!\n";
                setColor(WHITE);
                Sleep(1000);
                continue;
            }
            
            int billTypeIndex = choice - 1;
            
            system("cls");
            displayHeader();
            setColor(BRIGHT_WHITE);
            centerText("PAY " + billTypes[billTypeIndex] + " BILL");
            cout << "\n";
            
            for (int i = 0; i < billCategories[billTypeIndex].size(); i++) {
                cout << "     " << i+1 << ". " << billCategories[billTypeIndex][i] << "\n";
            }
            cout << "     0. Back\n\n";
            
            cout << "     Select provider: ";
            cin >> choice;
            
            if (choice == 0) continue;
            if (choice < 1 || choice > billCategories[billTypeIndex].size()) {
                setColor(BRIGHT_RED);
                cout << "\nInvalid selection!\n";
                setColor(WHITE);
                Sleep(1000);
                continue;
            }
            
            string billType = billTypes[billTypeIndex];
            string category = billCategories[billTypeIndex][choice-1];
            
            cout << "\n     Enter account/reference number: ";
            string accountNumber;
            cin >> accountNumber;
            
            cout << "     Enter amount to pay: ";
            float amount;
            cin >> amount;
            
            account->payBill(billType, category, amount);
            
            cout << "\n";
            system("pause");
            return;
        }
    }
    
    void transferFundsMenu(Account* sender) {
        system("cls");
        displayHeader();
        setColor(BRIGHT_WHITE);
        centerText("TRANSFER FUNDS");
        cout << "\n";
        
        cout << "     Select recipient:\n";
        for (int i = 0; i < MAX_CUSTOMERS; i++) {
            if (customers[i] != sender) {
                cout << "     " << i+1 << ". " << customers[i]->getName() 
                     << " (" << customers[i]->getCardNumber().substr(9) << ")\n";
            }
        }
        cout << "     0. Back to Main Menu\n\n";
        
        cout << "     Enter choice: ";
        int choice;
        cin >> choice;
        
        if (choice == 0) return;
        if (choice < 1 || choice > MAX_CUSTOMERS || customers[choice-1] == sender) {
            setColor(BRIGHT_RED);
            cout << "\nInvalid selection!\n";
            setColor(WHITE);
            Sleep(1000);
            return;
        }
        
        Account* recipient = customers[choice-1];
        
        cout << "\n     Enter amount to transfer: ";
        float amount;
        cin >> amount;
        
        sender->transfer(recipient, amount);
        
        cout << "\n";
        system("pause");
    }
    
    void internationalTransferMenu(Account* account) {
        system("cls");
        displayHeader();
        setColor(BRIGHT_WHITE);
        centerText("INTERNATIONAL TRANSFER");
        cout << "\n";
        
        cout << "     Select currency:\n";
        cout << "     1. US Dollar (USD)\n";
        cout << "     2. Euro (EUR)\n";
        cout << "     3. British Pound (GBP)\n";
        cout << "     4. UAE Dirham (AED)\n";
        cout << "     5. Saudi Riyal (SAR)\n";
        cout << "     0. Back\n\n";
        
        cout << "     Enter choice: ";
        int currencyChoice;
        cin >> currencyChoice;
        
        if (currencyChoice == 0) return;
        
        string currency;
        switch (currencyChoice) {
            case 1: currency = "USD"; break;
            case 2: currency = "EUR"; break;
            case 3: currency = "GBP"; break;
            case 4: currency = "AED"; break;
            case 5: currency = "SAR"; break;
            default:
                setColor(BRIGHT_RED);
                cout << "\nInvalid currency selection!\n";
                setColor(WHITE);
                Sleep(1000);
                return;
        }
        
        cout << "\n     Enter recipient's IBAN: ";
        string iban;
        cin >> iban;
        
        cout << "     Enter recipient name: ";
        string recipientName;
        cin.ignore();
        getline(cin, recipientName);
        
        cout << "     Enter bank name: ";
        string bankName;
        getline(cin, bankName);
        
        cout << "     Enter country: ";
        string country;
        getline(cin, country);
        
        cout << "     Enter amount (in " << currency << "): ";
        float foreignAmount;
        cin >> foreignAmount;
        
        float amountPKR = foreignAmount * exchangeRates[currency];
        float fee = 2000.0;
        float totalDebit = amountPKR + fee;
        
        if (totalDebit > account->getBalance()) {
            setColor(BRIGHT_RED);
            cout << "\nInsufficient balance for transfer!\n";
            cout << "Required: " << totalDebit << " PKR\n";
            cout << "Available: " << account->getBalance() << " PKR\n";
            setColor(WHITE);
            Sleep(1500);
            return;
        }
        
        system("cls");
        displayHeader();
        setColor(BRIGHT_WHITE);
        centerText("CONFIRM INTERNATIONAL TRANSFER");
        cout << "\n";
        
        cout << "     Recipient: " << recipientName << "\n";
        cout << "     IBAN: " << iban << "\n";
        cout << "     Bank: " << bankName << ", " << country << "\n";
        cout << "     Amount: " << foreignAmount << " " << currency << " (" << amountPKR << " PKR)\n";
        cout << "     Exchange Rate: 1 " << currency << " = " << exchangeRates[currency] << " PKR\n";
        cout << "     Fee: " << fee << " PKR\n";
        cout << "     Total debit: " << totalDebit << " PKR\n\n";
        
        cout << "     1. Confirm and Transfer\n";
        cout << "     0. Cancel\n\n";
        
        cout << "     Enter choice: ";
        int choice;
        cin >> choice;
        
        if (choice == 1) {
            if (account->withdraw(totalDebit)) {
                account->addTransaction("Intl Transfer", totalDebit, 
                                      "To: " + recipientName + " (" + country + ")");
                setColor(BRIGHT_GREEN);
                cout << "\nInternational transfer successful!\n";
                cout << "Transaction Reference: ITX" << (rand() % 900000 + 100000) << "\n";
                setColor(WHITE);
            }
        } else {
            setColor(BRIGHT_YELLOW);
            cout << "\nTransfer cancelled.\n";
            setColor(WHITE);
        }
        
        cout << "\n";
        system("pause");
    }
    
    void customerMenu(Account* account) {
        while (true) {
            system("cls");
            displayHeader();
            
            setColor(BRIGHT_WHITE);
            cout << "Welcome, " << account->getName() << (account->getIsPremium() ? " (Premium)" : "") << "\n";
            cout << "Account: ****-****-" << account->getCardNumber().substr(9) << "\n\n";
            
            setColor(BRIGHT_CYAN);
            centerText("MAIN MENU");
            cout << "\n";
            
            setColor(WHITE);
            cout << "     1. Check Balance\n";
            cout << "     2. Withdraw Cash\n";
            cout << "     3. Deposit Cash\n";
            cout << "     4. Fast Cash\n";
            cout << "     5. Pay Bills\n";
            cout << "     6. Transfer Funds\n";
            cout << "     7. International Transfer\n";
            cout << "     8. Change PIN\n";
            cout << "     9. Transaction History\n";
            cout << "    10. Customer Service\n";
            cout << "     0. Exit\n\n";
            
            cout << "     Enter choice: ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1: {
                    system("cls");
                    displayHeader();
                    setColor(BRIGHT_WHITE);
                    centerText("ACCOUNT BALANCE");
                    cout << "\n";
                    
                    setColor(BRIGHT_YELLOW);
                    cout << "     Available Balance: " << account->getBalance() << "\n";
                    
                    if (account->getIsPremium()) {
                        cout << "     Daily Limit: " << PREMIUM_LIMIT << "\n";
                    } else {
                        cout << "     Daily Limit: " << BASIC_LIMIT << "\n";
                    }
                    
                    cout << "     Remaining Today: " << (account->getIsPremium() ? PREMIUM_LIMIT : BASIC_LIMIT) - account->getBalance() << "\n";
                    break;
                }
                    
                case 2: {
                    system("cls");
                    displayHeader();
                    setColor(BRIGHT_WHITE);
                    centerText("CASH WITHDRAWAL");
                    cout << "\n";
                    
                    cout << "     Enter amount: ";
                    float amount;
                    cin >> amount;
                    
                    account->withdraw(amount);
                    break;
                }
                    
                case 3: {
                    system("cls");
                    displayHeader();
                    setColor(BRIGHT_WHITE);
                    centerText("CASH DEPOSIT");
                    cout << "\n";
                    
                    cout << "     Enter amount: ";
                    float amount;
                    cin >> amount;
                    
                    account->deposit(amount);
                    break;
                }
                    
                case 4: {
                    system("cls");
                    displayHeader();
                    setColor(BRIGHT_WHITE);
                    centerText("FAST CASH");
                    cout << "\n";
                    
                    cout << "     1. 5,000\n";
                    cout << "     2. 10,000\n";
                    cout << "     3. 15,000\n";
                    cout << "     4. 20,000\n";
                    cout << "     5. 25,000\n";
                    cout << "     6. Other Amount\n";
                    cout << "     0. Back\n\n";
                    
                    cout << "     Enter choice: ";
                    int fastChoice;
                    cin >> fastChoice;
                    
                    float fastAmount = 0;
                    switch (fastChoice) {
                        case 1: fastAmount = 5000; break;
                        case 2: fastAmount = 10000; break;
                        case 3: fastAmount = 15000; break;
                        case 4: fastAmount = 20000; break;
                        case 5: fastAmount = 25000; break;
                        case 6: {
                            cout << "     Enter amount: ";
                            cin >> fastAmount;
                            break;
                        }
                        case 0: break;
                        default: {
                            setColor(BRIGHT_RED);
                            cout << "Invalid choice!\n";
                            setColor(WHITE);
                            Sleep(1000);
                            continue;
                        }
                    }
                    
                    if (fastChoice != 0 && fastAmount > 0) {
                        account->withdraw(fastAmount);
                    }
                    break;
                }
                    
                case 5:
                    payBillsMenu(account);
                    break;
                    
                case 6:
                    transferFundsMenu(account);
                    break;
                    
                case 7:
                    internationalTransferMenu(account);
                    break;
                    
                case 8: {
                    system("cls");
                    displayHeader();
                    setColor(BRIGHT_WHITE);
                    centerText("CHANGE PIN");
                    cout << "\n";
                    
                    // Step 1: Enter current PIN
                    cout << "     ----------------------------------\n";
                    cout << "     | STEP 1: ENTER CURRENT PIN     |\n";
                    cout << "     ----------------------------------\n";
                    cout << "     Enter current PIN: ";
                    string currentPin = getPin();
                    
                    if (stoi(currentPin) != account->getPin()) {
                        setColor(BRIGHT_RED);
                        cout << "\n     Incorrect current PIN!\n";
                        setColor(WHITE);
                        Sleep(1500);
                        break;
                    }
                    
                    // Step 2: Enter new PIN
                    cout << "\n     ----------------------------------\n";
                    cout << "     | STEP 2: ENTER NEW PIN         |\n";
                    cout << "     ----------------------------------\n";
                    cout << "     Enter new PIN: ";
                    string newPin1 = getPin();
                    
                    // Step 3: Re-enter new PIN
                    cout << "\n     ----------------------------------\n";
                    cout << "     | STEP 3: RE-ENTER NEW PIN      |\n";
                    cout << "     ----------------------------------\n";
                    cout << "     Re-enter new PIN: ";
                    string newPin2 = getPin();
                    
                    if (newPin1 != newPin2) {
                        setColor(BRIGHT_RED);
                        cout << "\n     PINs do not match!\n";
                        setColor(WHITE);
                        Sleep(1500);
                        break;
                    }
                    
                    account->changePin(stoi(newPin1));
                    Sleep(1500);
                    break;
                }
                    
                case 9: {
                    system("cls");
                    displayHeader();
                    setColor(BRIGHT_WHITE);
                    centerText("TRANSACTION HISTORY");
                    cout << "\n";
                    
                    account->showTransactions();
                    break;
                }
                    
                case 10:
                    displayCustomerService();
                    break;
                    
                case 0:
                    return;
                    
                default:
                    setColor(BRIGHT_RED);
                    cout << "Invalid choice!\n";
                    setColor(WHITE);
            }
            
            cout << "\n";
            system("pause");
        }
    }
    
    void mainMenu() {
        while (true) {
            displayWelcomeScreen();
            
            setColor(BRIGHT_WHITE);
            centerText("SELECT OPTION");
            cout << "\n";
            
            cout << "     1. Owner Login\n";
            cout << "     2. Customer Login\n";
            cout << "     0. Exit\n\n";
            
            cout << "     Enter choice: ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1:
                    ownerLogin();
                    break;
                    
                case 2: {
                    Account* account = authenticateCustomer();
                    if (account) {
                        customerMenu(account);
                    }
                    break;
                }
                    
                case 0:
                    return;
                    
                default:
                    setColor(BRIGHT_RED);
                    cout << "Invalid choice!\n";
                    setColor(WHITE);
                    Sleep(1000);
            }
        }
    }
    
    void ownerLogin() {
        system("cls");
        displayHeader();
        setColor(BRIGHT_WHITE);
        centerText("OWNER LOGIN");
        cout << "\n";
        
        cout << "     Enter username: ";
        string username;
        cin >> username;
        
        cout << "     Enter PIN: ";
        string pinStr = getPin();
        int pin = stoi(pinStr);
        
        if (username == ownerName && pin == ownerPin) {
            ownerMenu(*this);
        } else {
            setColor(BRIGHT_RED);
            cout << "\n     Invalid credentials!\n";
            setColor(WHITE);
            Sleep(1500);
        }
    }
};

void ownerMenu(ATM& atm) {
    while (true) {
        system("cls");
        displayHeader();
        setColor(BRIGHT_WHITE);
        centerText("OWNER MENU");
        cout << "\n";
        
        cout << "     1. Check Available Cash\n";
        cout << "     2. Add Cash\n";
        cout << "     3. Check Roll Slips\n";
        cout << "     4. Add Roll Slips\n";
        cout << "     5. View All Transactions\n";
        cout << "     0. Exit\n\n";
        
        cout << "     Enter choice: ";
        
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1: {
                system("cls");
                displayHeader();
                setColor(BRIGHT_WHITE);
                centerText("AVAILABLE CASH");
                cout << "\n";
                
                setColor(BRIGHT_YELLOW);
                cout << "     Current Cash: " << atm.availableCash << "\n";
                break;
            }
                
            case 2: {
                system("cls");
                displayHeader();
                setColor(BRIGHT_WHITE);
                centerText("ADD CASH");
                cout << "\n";
                
                cout << "     Enter denomination (500/1000/5000): ";
                int denom;
                cin >> denom;
                if (denom != 500 && denom != 1000 && denom != 5000) {
                    setColor(BRIGHT_RED);
                    cout << "\n     Invalid denomination!\n";
                    setColor(WHITE);
                    Sleep(1500);
                    break;
                }
                cout << "     Enter quantity: ";
                int qty;
                cin >> qty;
                atm.availableCash += denom * qty;
                
                setColor(BRIGHT_GREEN);
                cout << "\n     Cash added successfully!\n";
                setColor(WHITE);
                Sleep(1500);
                break;
            }
                
            case 3: {
                system("cls");
                displayHeader();
                setColor(BRIGHT_WHITE);
                centerText("ROLL SLIPS STATUS");
                cout << "\n";
                
                setColor(BRIGHT_YELLOW);
                cout << "     Available Roll Slips: " << atm.rollSlips << "\n";
                break;
            }
                
            case 4: {
                system("cls");
                displayHeader();
                setColor(BRIGHT_WHITE);
                centerText("ADD ROLL SLIPS");
                cout << "\n";
                
                cout << "     Enter quantity to add: ";
                int qty;
                cin >> qty;
                atm.rollSlips += qty;
                
                setColor(BRIGHT_GREEN);
                cout << "\n     Roll slips added successfully!\n";
                setColor(WHITE);
                Sleep(1500);
                break;
            }
                
            case 5: {
                system("cls");
                displayHeader();
                setColor(BRIGHT_WHITE);
                centerText("ALL TRANSACTIONS");
                cout << "\n";
                
                for (int i = 0; i < MAX_CUSTOMERS; i++) {
                    setColor(BRIGHT_CYAN);
                    cout << "Customer: " << atm.customers[i]->getName() << "\n";
                    setColor(WHITE);
                    atm.customers[i]->showTransactions();
                    cout << "\n";
                }
                break;
            }
                
            case 0:
                return;
                
            default:
                setColor(BRIGHT_RED);
                cout << "Invalid choice!\n";
                setColor(WHITE);
        }
        
        cout << "\n";
        system("pause");
    }
}

int main() {
    // Set console title
    SetConsoleTitle("SAKA ATM Simulator");
    
    // Set console size
    system("mode con: cols=65 lines=30");
    
    ATM atm;
    atm.mainMenu();
    return 0;
}