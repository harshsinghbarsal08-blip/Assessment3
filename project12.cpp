#include <iostream>
#include <string>
#include <iomanip> 
#include <limits>  
#include <vector>  
#include <fstream> 
#include <stack>   
#include <functional> 

using namespace std;


const char KEY = 'K';


string encryptDecrypt(string data);

class Transaction {
public:
    string date;
    string category;
    string description;
    double amount;

    Transaction() {}

    Transaction(string d, string c, string desc, double a) {
        date = d;
        category = c;
        description = desc;
        amount = a;
    }

    void display_info() {
        cout << "-------------------------" << endl;
        cout << "  Date: " << date << endl;
        cout << "  Category: " << category << endl;
        cout << "  Description: " << description << endl;
        cout << "  Amount: $" << fixed << setprecision(2) << amount << endl;
    }


    string toFileString() {
        return date + "," + category + "," + description + "," + to_string(amount);
    }
};


struct User {
    string username; // Added authentication system
    size_t passwordHash;
    string role;
};


stack<Transaction> recentTransactions;


string encryptDecrypt(string data) {
    string output = data;
    for (int i = 0; i < data.size(); i++) {
        output[i] = data[i] ^ KEY;
    }
    return output;
}


void saveTransactions(const vector<Transaction>& tracker) {
    ofstream outFile("transactions.txt");
    if (!outFile) {
        cout << "Error: Could not save data to file!" << endl;
        return;
    }

    for (int i = 0; i < tracker.size(); i++) {
        Transaction t = tracker[i];
        // simple CSV style: date,category,description,amount
        string line = t.date + "," + t.category + "," + t.description + "," + to_string(t.amount);


        outFile << encryptDecrypt(line) << endl;
    }
    outFile.close();
    cout << "Data saved securely." << endl;
}


void loadTransactions(vector<Transaction>& tracker) {
    ifstream inFile("transactions.txt");
    if (!inFile) {
        cout << "No existing data found. Starting fresh." << endl;
        return;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;


        string decrypted = encryptDecrypt(line);


        string date, category, desc, amtStr;
        int pos1 = decrypted.find(',');
        int pos2 = decrypted.find(',', pos1 + 1);
        int pos3 = decrypted.find(',', pos2 + 1);

        if (pos1 != -1 && pos2 != -1 && pos3 != -1) {
            date = decrypted.substr(0, pos1);
            category = decrypted.substr(pos1 + 1, pos2 - pos1 - 1);
            desc = decrypted.substr(pos2 + 1, pos3 - pos2 - 1);
            amtStr = decrypted.substr(pos3 + 1);

            try {
                double amount = stod(amtStr);
                tracker.push_back(Transaction(date, category, desc, amount));
            }
            catch (...) {

            }
        }
    }
    inFile.close();
}


bool login(string& userRole) {
    // Admin Password: "admin123", User Password: "user123"
    vector<User> users;
    users.push_back({ "admin", hash<string>{}("admin123"), "admin" });
    users.push_back({ "user", hash<string>{}("user123"), "standard" });

    string inputUser, inputPass;
    cout << "\n=== Login System ===" << endl;

    while (true) {
        cout << "Username: ";
        cin >> inputUser;
        cout << "Password: ";
        cin >> inputPass;

        size_t inputHash = hash<string>{}(inputPass); // Hash input to compare 

        for (int i = 0; i < users.size(); i++) {
            if (users[i].username == inputUser && users[i].passwordHash == inputHash) {
                cout << "Login successful! Welcome, " << users[i].role << "." << endl;
                userRole = users[i].role;
                return true;
            }
        }
        cout << "Invalid credentials. Try again." << endl;
    }
}

void menu(string role) {
    cout << "\n--- Personal Finance Tracker (Logged in as: " << role << ") ---" << endl;
    cout << "1. Add Transaction" << endl;
    cout << "2. Delete Transaction " << (role == "admin" ? "" : "(Admin Only)") << endl; // RBAC indication
    cout << "3. Search Transactions" << endl;
    cout << "4. Display All Transactions" << endl;
    cout << "5. Sort Transactions (by Amount)" << endl;
    cout << "6. View Recently Added (Stack)" << endl;
    cout << "7. Save & Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    // Part 2: Authenticate User
    string currentUserRole;
    login(currentUserRole);


    vector<Transaction> tracker;


    loadTransactions(tracker);

    int option = 0;
    string date, category, description;
    double amount;

    do {
        menu(currentUserRole);

        while (!(cin >> option)) {
            cout << "Invalid input. Please enter a number (1-7): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (option) {
        case 1:
            // Add Transaction
            cout << "Enter Date (DD/MM/YYYY): ";
            cin >> date;
            cout << "Enter Category (e.g., Food): ";
            cin >> category;
            cout << "Enter Description: ";
            cin.ignore();
            getline(cin, description);
            cout << "Enter Amount: ";

            while (!(cin >> amount)) {
                cout << "Invalid amount. Please enter a number: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }


            tracker.push_back(Transaction(date, category, description, amount));


            recentTransactions.push(tracker.back());

            cout << "Transaction added." << endl;
            break;

        case 2:

            if (currentUserRole != "admin") {
                cout << "Access Denied: Only Admins can delete transactions." << endl;
            }
            else {
                if (tracker.empty()) {
                    cout << "No transactions to delete." << endl;
                }
                else {
                    int index;
                    cout << "Enter the Transaction # to delete (1 to " << tracker.size() << "): ";
                    while (!(cin >> index) || index < 1 || index > tracker.size()) {
                        cout << "Invalid number. Enter a valid ID: ";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }

                    // Erase from vector
                    tracker.erase(tracker.begin() + index - 1);
                    cout << "Transaction #" << index << " deleted." << endl;
                }
            }
            break;

        case 3:
            // Search
            if (tracker.empty()) {
                cout << "No transactions to search." << endl;
            }
            else {
                string searchCategory;
                cout << "Enter category to search for: ";
                cin >> searchCategory;
                bool found = false;
                for (int i = 0; i < tracker.size(); i++) {
                    if (tracker[i].category == searchCategory) {
                        tracker[i].display_info();
                        found = true;
                    }
                }
                if (!found) {
                    cout << "No transactions found." << endl;
                }
            }
            break;

        case 4:
            // Display All
            if (tracker.empty()) {
                cout << "No transactions to display." << endl;
            }
            else {
                cout << "\n--- All Transactions ---" << endl;
                for (int i = 0; i < tracker.size(); i++) {
                    cout << "Transaction #" << (i + 1) << endl;
                    tracker[i].display_info();
                }
            }
            break;

        case 5:
            // Sort Transactions
            if (tracker.size() < 2) {
                cout << "Not enough transactions to sort." << endl;
            }
            else {
                // Bubble Sort adapted for vector
                for (int i = 0; i < tracker.size() - 1; i++) {
                    for (int j = 0; j < tracker.size() - i - 1; j++) {
                        if (tracker[j].amount > tracker[j + 1].amount) {
                            Transaction temp = tracker[j];
                            tracker[j] = tracker[j + 1];
                            tracker[j + 1] = temp;
                        }
                    }
                }
                cout << "Transactions sorted by amount." << endl;
            }
            break;

        case 6:

            if (recentTransactions.empty()) {
                cout << "No recent transactions in this session." << endl;
            }
            else {
                cout << "Most recently added transaction:" << endl;
                recentTransactions.top().display_info();
            }
            break;

        case 7:

            saveTransactions(tracker);
            cout << "Exiting program." << endl;
            break;

        default:
            cout << "Invalid choice. Please select from 1-7." << endl;
        }

    } while (option != 7);

    return 0;
}