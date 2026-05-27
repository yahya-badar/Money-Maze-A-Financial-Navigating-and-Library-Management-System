#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <fstream>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <conio.h>
#include <algorithm>
#include <map>
#include <limits>

using namespace std;

// ==================== FILE-BASED DATABASE ====================
class FileDatabase {
private:
    string usersFile = "users.txt";
    string accountsFile = "accounts.txt";
    string transactionsFile = "transactions.txt";
    string booksFile = "books.txt";
    string adminCodesFile = "admin_codes.txt";
    
public:
    // User structure
    struct User {
        int id;
        string username;
        string password;
        string email;
        string role;
        string created_at;
        bool is_approved; // For admin/staff approval system
    };
    
    // Account structure
    struct Account {
        int account_number;
        int user_id;
        string name;
        string cnic;
        string pin;
        double balance;
        string account_type;
        string created_at;
    };
    
    // Transaction structure
    struct Transaction {
        int id;
        int account_number;
        string type;
        double amount;
        double balance_after;
        string timestamp;
    };
    
    // Book structure
    struct Book {
        int id;
        string title;
        string author;
        bool is_available;
        string issued_to;
        string issued_email;
        string issue_date;
    };
    
    // ========== USER MANAGEMENT ==========
    vector<User> loadUsers() {
        vector<User> users;
        ifstream file(usersFile);
        if (file.is_open()) {
            User user;
            string line;
            while (getline(file, line)) {
                if (line == "---") {
                    users.push_back(user);
                    continue;
                }
                
                size_t pos = line.find(":");
                if (pos != string::npos) {
                    string key = line.substr(0, pos);
                    string value = line.substr(pos + 1);
                    
                    if (key == "id") user.id = stoi(value);
                    else if (key == "username") user.username = value;
                    else if (key == "password") user.password = value;
                    else if (key == "email") user.email = value;
                    else if (key == "role") user.role = value;
                    else if (key == "created_at") user.created_at = value;
                    else if (key == "is_approved") user.is_approved = (value == "1");
                }
            }
            file.close();
        }
        return users;
    }
    
    void saveUsers(const vector<User>& users) {
        ofstream file(usersFile);
        if (file.is_open()) {
            for (const auto& user : users) {
                file << "id:" << user.id << endl;
                file << "username:" << user.username << endl;
                file << "password:" << user.password << endl;
                file << "email:" << user.email << endl;
                file << "role:" << user.role << endl;
                file << "created_at:" << user.created_at << endl;
                file << "is_approved:" << (user.is_approved ? "1" : "0") << endl;
                file << "---" << endl;
            }
            file.close();
        }
    }
    
    // ========== ACCOUNT MANAGEMENT ==========
    vector<Account> loadAccounts() {
        vector<Account> accounts;
        ifstream file(accountsFile);
        if (file.is_open()) {
            Account account;
            string line;
            while (getline(file, line)) {
                if (line == "---") {
                    accounts.push_back(account);
                    continue;
                }
                
                size_t pos = line.find(":");
                if (pos != string::npos) {
                    string key = line.substr(0, pos);
                    string value = line.substr(pos + 1);
                    
                    if (key == "account_number") account.account_number = stoi(value);
                    else if (key == "user_id") account.user_id = stoi(value);
                    else if (key == "name") account.name = value;
                    else if (key == "cnic") account.cnic = value;
                    else if (key == "pin") account.pin = value;
                    else if (key == "balance") account.balance = stod(value);
                    else if (key == "account_type") account.account_type = value;
                    else if (key == "created_at") account.created_at = value;
                }
            }
            file.close();
        }
        return accounts;
    }
    
    void saveAccounts(const vector<Account>& accounts) {
        ofstream file(accountsFile);
        if (file.is_open()) {
            for (const auto& account : accounts) {
                file << "account_number:" << account.account_number << endl;
                file << "user_id:" << account.user_id << endl;
                file << "name:" << account.name << endl;
                file << "cnic:" << account.cnic << endl;
                file << "pin:" << account.pin << endl;
                file << "balance:" << fixed << setprecision(2) << account.balance << endl;
                file << "account_type:" << account.account_type << endl;
                file << "created_at:" << account.created_at << endl;
                file << "---" << endl;
            }
            file.close();
        }
    }
    
    // ========== TRANSACTION MANAGEMENT ==========
    vector<Transaction> loadTransactions() {
        vector<Transaction> transactions;
        ifstream file(transactionsFile);
        if (file.is_open()) {
            Transaction transaction;
            string line;
            while (getline(file, line)) {
                if (line == "---") {
                    transactions.push_back(transaction);
                    continue;
                }
                
                size_t pos = line.find(":");
                if (pos != string::npos) {
                    string key = line.substr(0, pos);
                    string value = line.substr(pos + 1);
                    
                    if (key == "id") transaction.id = stoi(value);
                    else if (key == "account_number") transaction.account_number = stoi(value);
                    else if (key == "type") transaction.type = value;
                    else if (key == "amount") transaction.amount = stod(value);
                    else if (key == "balance_after") transaction.balance_after = stod(value);
                    else if (key == "timestamp") transaction.timestamp = value;
                }
            }
            file.close();
        }
        return transactions;
    }
    
    void saveTransactions(const vector<Transaction>& transactions) {
        ofstream file(transactionsFile);
        if (file.is_open()) {
            for (const auto& transaction : transactions) {
                file << "id:" << transaction.id << endl;
                file << "account_number:" << transaction.account_number << endl;
                file << "type:" << transaction.type << endl;
                file << "amount:" << fixed << setprecision(2) << transaction.amount << endl;
                file << "balance_after:" << fixed << setprecision(2) << transaction.balance_after << endl;
                file << "timestamp:" << transaction.timestamp << endl;
                file << "---" << endl;
            }
            file.close();
        }
    }
    
    // ========== BOOK MANAGEMENT ==========
    vector<Book> loadBooks() {
        vector<Book> books;
        ifstream file(booksFile);
        if (file.is_open()) {
            Book book;
            string line;
            while (getline(file, line)) {
                if (line == "---") {
                    books.push_back(book);
                    continue;
                }
                
                size_t pos = line.find(":");
                if (pos != string::npos) {
                    string key = line.substr(0, pos);
                    string value = line.substr(pos + 1);
                    
                    if (key == "id") book.id = stoi(value);
                    else if (key == "title") book.title = value;
                    else if (key == "author") book.author = value;
                    else if (key == "is_available") book.is_available = (value == "1");
                    else if (key == "issued_to") book.issued_to = value;
                    else if (key == "issued_email") book.issued_email = value;
                    else if (key == "issue_date") book.issue_date = value;
                }
            }
            file.close();
        }
        return books;
    }
    
    void saveBooks(const vector<Book>& books) {
        ofstream file(booksFile);
        if (file.is_open()) {
            for (const auto& book : books) {
                file << "id:" << book.id << endl;
                file << "title:" << book.title << endl;
                file << "author:" << book.author << endl;
                file << "is_available:" << (book.is_available ? "1" : "0") << endl;
                file << "issued_to:" << book.issued_to << endl;
                file << "issued_email:" << book.issued_email << endl;
                file << "issue_date:" << book.issue_date << endl;
                file << "---" << endl;
            }
            file.close();
        }
    }
    
    // ========== ADMIN CODES MANAGEMENT ==========
    void saveAdminCodes() {
        ofstream file(adminCodesFile);
        if (file.is_open()) {
            // Default admin and staff codes
            file << "ADMIN123:admin" << endl;  // Admin code: ADMIN123
            file << "STAFF456:staff" << endl;  // Staff code: STAFF456
            file.close();
        }
    }
    
    bool verifyAdminCode(const string& code, string& role) {
        ifstream file(adminCodesFile);
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                size_t pos = line.find(":");
                if (pos != string::npos) {
                    string storedCode = line.substr(0, pos);
                    string storedRole = line.substr(pos + 1);
                    
                    if (code == storedCode) {
                        role = storedRole;
                        return true;
                    }
                }
            }
            file.close();
        }
        return false;
    }
    
    // ========== UTILITY FUNCTIONS ==========
    string getCurrentTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        string timeStr(dt);
        timeStr.pop_back();
        return timeStr;
    }
    
    int getNextId(const string& type) {
        if (type == "user") {
            auto users = loadUsers();
            int maxId = 0;
            for (const auto& user : users) {
                if (user.id > maxId) maxId = user.id;
            }
            return maxId + 1;
        } else if (type == "account") {
            auto accounts = loadAccounts();
            int maxId = 0;
            for (const auto& acc : accounts) {
                if (acc.account_number > maxId) maxId = acc.account_number;
            }
            return maxId + 1;
        } else if (type == "transaction") {
            auto transactions = loadTransactions();
            int maxId = 0;
            for (const auto& trans : transactions) {
                if (trans.id > maxId) maxId = trans.id;
            }
            return maxId + 1;
        } else if (type == "book") {
            auto books = loadBooks();
            int maxId = 0;
            for (const auto& book : books) {
                if (book.id > maxId) maxId = book.id;
            }
            return maxId + 1;
        }
        return 1;
    }
    
    void initializeDefaultData() {
        // Check if users file exists
        ifstream check(usersFile);
        if (!check.good()) {
            vector<User> users;
            
            // Create super admin (auto-approved)
            User superAdmin;
            superAdmin.id = 1;
            superAdmin.username = "superadmin";
            superAdmin.password = "super123";
            superAdmin.email = "superadmin@bank.com";
            superAdmin.role = "admin";
            superAdmin.created_at = getCurrentTime();
            superAdmin.is_approved = true;
            users.push_back(superAdmin);
            
            // Create default admin (auto-approved)
            User admin;
            admin.id = 2;
            admin.username = "admin";
            admin.password = "admin123";
            admin.email = "admin@bank.com";
            admin.role = "admin";
            admin.created_at = getCurrentTime();
            admin.is_approved = true;
            users.push_back(admin);
            
            // Create default staff (auto-approved)
            User staff;
            staff.id = 3;
            staff.username = "staff";
            staff.password = "staff123";
            staff.email = "staff@bank.com";
            staff.role = "staff";
            staff.created_at = getCurrentTime();
            staff.is_approved = true;
            users.push_back(staff);
            
            saveUsers(users);
            
            // Save admin codes
            saveAdminCodes();
            
            // Initialize library books
            vector<Book> books;
            vector<pair<string, string>> sampleBooks = {
                {"The Great Gatsby", "F. Scott Fitzgerald"},
                {"1984", "George Orwell"},
                {"To Kill a Mockingbird", "Harper Lee"},
                {"Pride and Prejudice", "Jane Austen"},
                {"The Catcher in the Rye", "J.D. Salinger"},
                {"Harry Potter and the Philosopher's Stone", "J.K. Rowling"},
                {"The Hobbit", "J.R.R. Tolkien"}
            };
            
            for (int i = 0; i < sampleBooks.size(); i++) {
                Book book;
                book.id = i + 1;
                book.title = sampleBooks[i].first;
                book.author = sampleBooks[i].second;
                book.is_available = true;
                book.issued_to = "";
                book.issued_email = "";
                book.issue_date = "";
                books.push_back(book);
            }
            
            saveBooks(books);
            
            cout << "\n========================================\n";
            cout << "  SYSTEM INITIALIZED WITH DEFAULT DATA\n";
            cout << "========================================\n";
            cout << "Super Admin: superadmin / super123\n";
            cout << "Default Admin: admin / admin123\n";
            cout << "Default Staff: staff / staff123\n";
            cout << "Admin Code: ADMIN123\n";
            cout << "Staff Code: STAFF456\n";
            cout << "========================================\n\n";
        }
        check.close();
    }
};

// ==================== AUTHENTICATION SYSTEM ====================
class AuthSystem {
private:
    FileDatabase db;
    
public:
    // Public password input method
    string getMaskedPassword() {
        string password;
        char ch;
        while ((ch = _getch()) != '\r') {
            if (ch == '\b') {
                if (!password.empty()) {
                    cout << "\b \b";
                    password.pop_back();
                }
            } else {
                cout << '*';
                password += ch;
            }
        }
        cout << endl;
        return password;
    }
    
    // ========== USER SIGNUP ==========
    bool userSignup() {
        string username, password, email;
        
        cout << "\n========================================\n";
        cout << "           CUSTOMER SIGNUP\n";
        cout << "========================================\n";
        
        cout << "Enter Username: ";
        cin >> username;
        
        // Check if username already exists
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.username == username) {
                cout << "Username already exists! Please choose another.\n";
                return false;
            }
        }
        
        cout << "Enter Password: ";
        password = getMaskedPassword();
        
        cout << "Confirm Password: ";
        string confirmPass = getMaskedPassword();
        
        if (password != confirmPass) {
            cout << "Passwords do not match!\n";
            return false;
        }
        
        cout << "Enter Email: ";
        cin >> email;
        
        // Validate email (simple check)
        if (email.find('@') == string::npos) {
            cout << "Invalid email format!\n";
            return false;
        }
        
        // Check if email already exists
        for (const auto& user : users) {
            if (user.email == email) {
                cout << "Email already registered!\n";
                return false;
            }
        }
        
        // Create new user
        FileDatabase::User newUser;
        newUser.id = db.getNextId("user");
        newUser.username = username;
        newUser.password = password;
        newUser.email = email;
        newUser.role = "customer";
        newUser.created_at = db.getCurrentTime();
        newUser.is_approved = true; // Customers are auto-approved
        
        users.push_back(newUser);
        db.saveUsers(users);
        
        cout << "\n========================================\n";
        cout << "     CUSTOMER SIGNUP SUCCESSFUL!\n";
        cout << "========================================\n";
        cout << "Username: " << username << endl;
        cout << "User ID: " << newUser.id << endl;
        cout << "Role: Customer\n";
        cout << "Status: Approved (Auto)\n";
        cout << "You can now login to the system.\n";
        
        return true;
    }
    
    // ========== ADMIN SIGNUP ==========
    bool adminSignup() {
        string username, password, email, adminCode;
        
        cout << "\n========================================\n";
        cout << "            ADMIN SIGNUP\n";
        cout << "========================================\n";
        
        cout << "NOTE: You need an Admin Code to register as Admin.\n";
        cout << "Enter Admin Code: ";
        cin >> adminCode;
        
        string role;
        if (!db.verifyAdminCode(adminCode, role) || role != "admin") {
            cout << "Invalid Admin Code! Access denied.\n";
            return false;
        }
        
        cout << "\nAdmin Code verified!\n";
        cout << "Enter Username: ";
        cin >> username;
        
        // Check if username already exists
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.username == username) {
                cout << "Username already exists! Please choose another.\n";
                return false;
            }
        }
        
        cout << "Enter Password: ";
        password = getMaskedPassword();
        
        cout << "Confirm Password: ";
        string confirmPass = getMaskedPassword();
        
        if (password != confirmPass) {
            cout << "Passwords do not match!\n";
            return false;
        }
        
        cout << "Enter Email: ";
        cin >> email;
        
        // Validate email
        if (email.find('@') == string::npos) {
            cout << "Invalid email format!\n";
            return false;
        }
        
        // Check if email already exists
        for (const auto& user : users) {
            if (user.email == email) {
                cout << "Email already registered!\n";
                return false;
            }
        }
        
        // Create new admin user
        FileDatabase::User newUser;
        newUser.id = db.getNextId("user");
        newUser.username = username;
        newUser.password = password;
        newUser.email = email;
        newUser.role = "admin";
        newUser.created_at = db.getCurrentTime();
        newUser.is_approved = true; // Admins with code are auto-approved
        
        users.push_back(newUser);
        db.saveUsers(users);
        
        cout << "\n========================================\n";
        cout << "     ADMIN SIGNUP SUCCESSFUL!\n";
        cout << "========================================\n";
        cout << "Username: " << username << endl;
        cout << "User ID: " << newUser.id << endl;
        cout << "Role: Administrator\n";
        cout << "Status: Approved (Auto)\n";
        cout << "You can now login as Admin.\n";
        
        return true;
    }
    
    // ========== STAFF SIGNUP ==========
    bool staffSignup() {
        string username, password, email, staffCode;
        
        cout << "\n========================================\n";
        cout << "            STAFF SIGNUP\n";
        cout << "========================================\n";
        
        cout << "NOTE: You need a Staff Code to register as Staff.\n";
        cout << "Enter Staff Code: ";
        cin >> staffCode;
        
        string role;
        if (!db.verifyAdminCode(staffCode, role) || role != "staff") {
            cout << "Invalid Staff Code! Access denied.\n";
            return false;
        }
        
        cout << "\nStaff Code verified!\n";
        cout << "Enter Username: ";
        cin >> username;
        
        // Check if username already exists
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.username == username) {
                cout << "Username already exists! Please choose another.\n";
                return false;
            }
        }
        
        cout << "Enter Password: ";
        password = getMaskedPassword();
        
        cout << "Confirm Password: ";
        string confirmPass = getMaskedPassword();
        
        if (password != confirmPass) {
            cout << "Passwords do not match!\n";
            return false;
        }
        
        cout << "Enter Email: ";
        cin >> email;
        
        // Validate email
        if (email.find('@') == string::npos) {
            cout << "Invalid email format!\n";
            return false;
        }
        
        // Check if email already exists
        for (const auto& user : users) {
            if (user.email == email) {
                cout << "Email already registered!\n";
                return false;
            }
        }
        
        // Create new staff user
        FileDatabase::User newUser;
        newUser.id = db.getNextId("user");
        newUser.username = username;
        newUser.password = password;
        newUser.email = email;
        newUser.role = "staff";
        newUser.created_at = db.getCurrentTime();
        newUser.is_approved = true; // Staff with code are auto-approved
        
        users.push_back(newUser);
        db.saveUsers(users);
        
        cout << "\n========================================\n";
        cout << "     STAFF SIGNUP SUCCESSFUL!\n";
        cout << "========================================\n";
        cout << "Username: " << username << endl;
        cout << "User ID: " << newUser.id << endl;
        cout << "Role: Staff Member\n";
        cout << "Status: Approved (Auto)\n";
        cout << "You can now login as Staff.\n";
        
        return true;
    }
    
    // ========== LOGIN FUNCTIONS ==========
    pair<int, string> userLogin() {
        string username, password;
        
        cout << "\n========================================\n";
        cout << "              USER LOGIN\n";
        cout << "========================================\n";
        
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        password = getMaskedPassword();
        
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.username == username && user.password == password) {
                if (!user.is_approved) {
                    cout << "\nAccount not approved yet! Please wait for admin approval.\n";
                    return make_pair(-1, "");
                }
                cout << "\n========================================\n";
                cout << "     LOGIN SUCCESSFUL!\n";
                cout << "========================================\n";
                cout << "Welcome, " << user.username << "!\n";
                cout << "Role: " << user.role << endl;
                return make_pair(user.id, user.role);
            }
        }
        
        cout << "\nInvalid username or password!\n";
        return make_pair(-1, "");
    }
    
    bool adminLogin() {
        string username, password;
        
        cout << "\n========================================\n";
        cout << "             ADMIN LOGIN\n";
        cout << "========================================\n";
        
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        password = getMaskedPassword();
        
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.username == username && user.password == password && user.role == "admin") {
                if (!user.is_approved) {
                    cout << "\nAdmin account not approved yet!\n";
                    return false;
                }
                cout << "\nAdmin login successful! Welcome, " << user.username << "!\n";
                return true;
            }
        }
        
        cout << "Invalid admin credentials!\n";
        return false;
    }
    
    bool staffLogin() {
        string username, password;
        
        cout << "\n========================================\n";
        cout << "             STAFF LOGIN\n";
        cout << "========================================\n";
        
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        password = getMaskedPassword();
        
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.username == username && user.password == password && user.role == "staff") {
                if (!user.is_approved) {
                    cout << "\nStaff account not approved yet!\n";
                    return false;
                }
                cout << "\nStaff login successful! Welcome, " << user.username << "!\n";
                return true;
            }
        }
        
        cout << "Invalid staff credentials!\n";
        return false;
    }
    
    // ========== USER MANAGEMENT ==========
    string getUserInfo(int userId) {
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.id == userId) {
                return user.username + " (" + user.role + ")";
            }
        }
        return "Unknown User";
    }
    
    string getUserEmail(int userId) {
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.id == userId) {
                return user.email;
            }
        }
        return "";
    }
    
    // Change password
    bool changePassword(int userId) {
        string oldPass, newPass, confirmPass;
        
        cout << "\n========================================\n";
        cout << "          CHANGE PASSWORD\n";
        cout << "========================================\n";
        
        cout << "Enter current password: ";
        oldPass = getMaskedPassword();
        
        auto users = db.loadUsers();
        for (auto& user : users) {
            if (user.id == userId && user.password == oldPass) {
                cout << "Enter new password: ";
                newPass = getMaskedPassword();
                cout << "Confirm new password: ";
                confirmPass = getMaskedPassword();
                
                if (newPass != confirmPass) {
                    cout << "Passwords do not match!\n";
                    return false;
                }
                
                user.password = newPass;
                db.saveUsers(users);
                cout << "Password changed successfully!\n";
                return true;
            }
        }
        
        cout << "Incorrect current password!\n";
        return false;
    }
    
    // ========== ADMIN FUNCTIONS ==========
    vector<FileDatabase::User> getPendingApprovals() {
        auto users = db.loadUsers();
        vector<FileDatabase::User> pending;
        for (const auto& user : users) {
            if (!user.is_approved && (user.role == "admin" || user.role == "staff")) {
                pending.push_back(user);
            }
        }
        return pending;
    }
    
    bool approveUser(int userId) {
        auto users = db.loadUsers();
        for (auto& user : users) {
            if (user.id == userId) {
                user.is_approved = true;
                db.saveUsers(users);
                return true;
            }
        }
        return false;
    }
    
    bool rejectUser(int userId) {
        auto users = db.loadUsers();
        for (auto it = users.begin(); it != users.end(); ++it) {
            if (it->id == userId) {
                users.erase(it);
                db.saveUsers(users);
                return true;
            }
        }
        return false;
    }
};

// ==================== BANKING SYSTEM ====================
class BankingSystem {
private:
    FileDatabase db;
    AuthSystem auth;
    int currentUserId = -1;
    string currentUserRole = "";
    string currentUsername = "";
    
    void displayHeader(const string& title) {
        cout << "\n========================================\n";
        cout << "          " << title << "\n";
        cout << "========================================\n";
    }
    
    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    void waitForEnter() {
        cout << "\nPress Enter to continue...";
        clearInputBuffer();
        cin.get();
    }
    
public:
    BankingSystem() {
        db.initializeDefaultData();
    }
    
    // ==================== MAIN MENU ====================
    void mainMenu() {
        while (true) {
            displayHeader("MONEY MAZE FINANCIAL NAVIGATING SYSTEM");
            cout << "1. Customer Signup\n";
            cout << "2. Admin Signup (Requires Admin Code)\n";
            cout << "3. Staff Signup (Requires Staff Code)\n";
            cout << "4. User Login (Customers/Admins/Staff)\n";
            cout << "5. Admin Login\n";
            cout << "6. Staff Login\n";
            cout << "7. ATM Withdrawal (For Customers)\n";
            cout << "8. Exit\n";
            cout << "========================================\n";
            cout << "Enter choice: ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1:
                    auth.userSignup();
                    waitForEnter();
                    break;
                case 2:
                    auth.adminSignup();
                    waitForEnter();
                    break;
                case 3:
                    auth.staffSignup();
                    waitForEnter();
                    break;
                case 4:
                    userLoginHandler();
                    break;
                case 5:
                    adminLoginHandler();
                    break;
                case 6:
                    staffLoginHandler();
                    break;
                case 7:
                    atmWithdrawalPublic();
                    break;
                case 8:
                    cout << "\nThank you for using Money Maze Financial System!\n";
                    return;
                default:
                    cout << "Invalid choice! Please try again.\n";
                    waitForEnter();
            }
        }
    }
    
    // ==================== LOGIN HANDLERS ====================
    void userLoginHandler() {
        auto result = auth.userLogin();
        if (result.first != -1) {
            currentUserId = result.first;
            currentUserRole = result.second;
            currentUsername = auth.getUserInfo(currentUserId);
            
            if (currentUserRole == "customer") {
                customerDashboard();
            } else if (currentUserRole == "admin") {
                adminDashboard();
            } else if (currentUserRole == "staff") {
                staffDashboard();
            }
        } else {
            waitForEnter();
        }
    }
    
    void adminLoginHandler() {
        if (auth.adminLogin()) {
            currentUserId = 2; // Default admin ID
            currentUserRole = "admin";
            currentUsername = "admin";
            adminDashboard();
        } else {
            waitForEnter();
        }
    }
    
    void staffLoginHandler() {
        if (auth.staffLogin()) {
            currentUserId = 3; // Default staff ID
            currentUserRole = "staff";
            currentUsername = "staff";
            staffDashboard();
        } else {
            waitForEnter();
        }
    }
    
    // ==================== CUSTOMER DASHBOARD ====================
    void customerDashboard() {
        while (true) {
            displayHeader("CUSTOMER DASHBOARD");
            cout << "Welcome, " << currentUsername << "!\n";
            cout << "User ID: " << currentUserId << endl;
            cout << "========================================\n\n";
            
            cout << "1. Create Bank Account\n";
            cout << "2. View My Accounts\n";
            cout << "3. Deposit Money\n";
            cout << "4. Withdraw Money\n";
            cout << "5. View Account Balance\n";
            cout << "6. View Transaction History\n";
            cout << "7. ATM Withdrawal\n";
            cout << "8. Library System\n";
            cout << "9. Change Password\n";
            cout << "10. Logout\n";
            cout << "Enter choice: ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1: createAccount(); break;
                case 2: viewMyAccounts(); break;
                case 3: deposit(); break;
                case 4: withdraw(); break;
                case 5: viewBalance(); break;
                case 6: viewTransactions(); break;
                case 7: atmWithdrawal(); break;
                case 8: libraryMenu(); break;
                case 9: auth.changePassword(currentUserId); waitForEnter(); break;
                case 10: 
                    cout << "Logging out...\n";
                    currentUserId = -1;
                    currentUserRole = "";
                    currentUsername = "";
                    return;
                default: 
                    cout << "Invalid choice!\n";
            }
            
            if (choice != 10) {
                waitForEnter();
            }
        }
    }
    
    // ==================== ADMIN DASHBOARD ====================
    void adminDashboard() {
        while (true) {
            displayHeader("ADMIN DASHBOARD");
            cout << "Welcome, Administrator!\n";
            cout << "User: " << currentUsername << endl;
            cout << "========================================\n\n";
            
            cout << "1. Create Bank Account for Customer\n";
            cout << "2. View All Accounts\n";
            cout << "3. View All Users\n";
            cout << "4. Manage Pending Approvals\n";
            cout << "5. Search Account\n";
            cout << "6. Delete Account\n";
            cout << "7. View All Transactions\n";
            cout << "8. Library Management\n";
            cout << "9. Create New Staff User\n";
            cout << "10. Change Password\n";
            cout << "11. Logout\n";
            cout << "Enter choice: ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1: createAccountAdmin(); break;
                case 2: viewAllAccounts(); break;
                case 3: viewAllUsers(); break;
                case 4: manageApprovals(); break;
                case 5: searchAccount(); break;
                case 6: deleteAccount(); break;
                case 7: viewAllTransactions(); break;
                case 8: libraryMenu(); break;
                case 9: createStaffUser(); break;
                case 10: auth.changePassword(currentUserId); waitForEnter(); break;
                case 11: 
                    cout << "Logging out...\n";
                    currentUserId = -1;
                    currentUserRole = "";
                    currentUsername = "";
                    return;
                default: 
                    cout << "Invalid choice!\n";
            }
            
            if (choice != 11) {
                waitForEnter();
            }
        }
    }
    
    // ==================== STAFF DASHBOARD ====================
    void staffDashboard() {
        while (true) {
            displayHeader("STAFF DASHBOARD");
            cout << "Welcome, Staff Member!\n";
            cout << "User: " << currentUsername << endl;
            cout << "========================================\n\n";
            
            cout << "1. Deposit Money for Customer\n";
            cout << "2. Withdraw Money for Customer\n";
            cout << "3. View Account Balance\n";
            cout << "4. View Transaction History\n";
            cout << "5. Library Management\n";
            cout << "6. Change Password\n";
            cout << "7. Logout\n";
            cout << "Enter choice: ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1: deposit(); break;
                case 2: withdraw(); break;
                case 3: viewBalance(); break;
                case 4: viewTransactions(); break;
                case 5: libraryMenu(); break;
                case 6: auth.changePassword(currentUserId); waitForEnter(); break;
                case 7: 
                    cout << "Logging out...\n";
                    currentUserId = -1;
                    currentUserRole = "";
                    currentUsername = "";
                    return;
                default: 
                    cout << "Invalid choice!\n";
            }
            
            if (choice != 7) {
                waitForEnter();
            }
        }
    }
    
    // ==================== BANKING OPERATIONS ====================
    void createAccount() {
        displayHeader("CREATE BANK ACCOUNT");
        
        string name, cnic, pin, type;
        cin.ignore();
        cout << "Full Name: ";
        getline(cin, name);
        cout << "CNIC (13 digits): ";
        cin >> cnic;
        
        if (cnic.length() != 13) {
            cout << "CNIC must be 13 digits!\n";
            return;
        }
        
        cout << "PIN (4 digits): ";
        cin >> pin;
        
        if (pin.length() != 4) {
            cout << "PIN must be 4 digits!\n";
            return;
        }
        
        cout << "Account Type (Savings/Current): ";
        cin >> type;
        
        // Create account
        FileDatabase::Account newAccount;
        newAccount.account_number = db.getNextId("account");
        newAccount.user_id = currentUserId;
        newAccount.name = name;
        newAccount.cnic = cnic;
        newAccount.pin = pin;
        newAccount.balance = 500.0;
        newAccount.account_type = type;
        newAccount.created_at = db.getCurrentTime();
        
        auto accounts = db.loadAccounts();
        accounts.push_back(newAccount);
        db.saveAccounts(accounts);
        
        // Log transaction
        FileDatabase::Transaction trans;
        trans.id = db.getNextId("transaction");
        trans.account_number = newAccount.account_number;
        trans.type = "ACCOUNT CREATION";
        trans.amount = 500.0;
        trans.balance_after = 500.0;
        trans.timestamp = db.getCurrentTime();
        
        auto transactions = db.loadTransactions();
        transactions.push_back(trans);
        db.saveTransactions(transactions);
        
        cout << "\nAccount created successfully!\n";
        cout << "Account Number: " << newAccount.account_number << endl;
        cout << "Account Holder: " << name << endl;
        cout << "Account Type: " << type << endl;
        cout << "Initial Balance: $500.00\n";
        cout << "Please save your account number and PIN.\n";
    }
    
    void createAccountAdmin() {
        displayHeader("CREATE ACCOUNT FOR CUSTOMER");
        
        // First, get customer user ID
        cout << "Enter Customer User ID: ";
        int custUserId;
        cin >> custUserId;
        
        // Check if user exists
        auto users = db.loadUsers();
        bool userExists = false;
        string custName = "";
        for (const auto& user : users) {
            if (user.id == custUserId && user.role == "customer") {
                userExists = true;
                custName = user.username;
                break;
            }
        }
        
        if (!userExists) {
            cout << "Customer user not found!\n";
            return;
        }
        
        string name, cnic, pin, type;
        cin.ignore();
        cout << "Account Holder Full Name: ";
        getline(cin, name);
        cout << "CNIC (13 digits): ";
        cin >> cnic;
        
        if (cnic.length() != 13) {
            cout << "CNIC must be 13 digits!\n";
            return;
        }
        
        cout << "PIN (4 digits): ";
        cin >> pin;
        
        if (pin.length() != 4) {
            cout << "PIN must be 4 digits!\n";
            return;
        }
        
        cout << "Account Type (Savings/Current): ";
        cin >> type;
        
        // Create account
        FileDatabase::Account newAccount;
        newAccount.account_number = db.getNextId("account");
        newAccount.user_id = custUserId;
        newAccount.name = name;
        newAccount.cnic = cnic;
        newAccount.pin = pin;
        newAccount.balance = 500.0;
        newAccount.account_type = type;
        newAccount.created_at = db.getCurrentTime();
        
        auto accounts = db.loadAccounts();
        accounts.push_back(newAccount);
        db.saveAccounts(accounts);
        
        // Log transaction
        FileDatabase::Transaction trans;
        trans.id = db.getNextId("transaction");
        trans.account_number = newAccount.account_number;
        trans.type = "ACCOUNT CREATION (by Admin)";
        trans.amount = 500.0;
        trans.balance_after = 500.0;
        trans.timestamp = db.getCurrentTime();
        
        auto transactions = db.loadTransactions();
        transactions.push_back(trans);
        db.saveTransactions(transactions);
        
        cout << "\nAccount created successfully for customer!\n";
        cout << "Customer: " << custName << endl;
        cout << "Account Number: " << newAccount.account_number << endl;
        cout << "Account Holder: " << name << endl;
        cout << "Account Type: " << type << endl;
        cout << "Initial Balance: $500.00\n";
    }
    
    void viewMyAccounts() {
        displayHeader("MY BANK ACCOUNTS");
        
        auto accounts = db.loadAccounts();
        bool found = false;
        
        for (const auto& acc : accounts) {
            if (acc.user_id == currentUserId) {
                found = true;
                cout << "\nAccount Number: " << acc.account_number << endl;
                cout << "Account Holder: " << acc.name << endl;
                cout << "CNIC: " << acc.cnic << endl;
                cout << "Account Type: " << acc.account_type << endl;
                cout << "Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                cout << "Created: " << acc.created_at << endl;
                cout << "----------------------------------------\n";
            }
        }
        
        if (!found) {
            cout << "No accounts found. Create your first account!\n";
        }
    }
    
    void viewAllAccounts() {
        displayHeader("ALL BANK ACCOUNTS");
        
        auto accounts = db.loadAccounts();
        auto users = db.loadUsers();
        
        map<int, string> userNames;
        for (const auto& user : users) {
            userNames[user.id] = user.username;
        }
        
        if (accounts.empty()) {
            cout << "No accounts in the system.\n";
            return;
        }
        
        for (const auto& acc : accounts) {
            cout << "\nAccount Number: " << acc.account_number << endl;
            cout << "Account Holder: " << acc.name << endl;
            cout << "CNIC: " << acc.cnic << endl;
            cout << "Account Type: " << acc.account_type << endl;
            cout << "Balance: $" << fixed << setprecision(2) << acc.balance << endl;
            cout << "Owner: " << userNames[acc.user_id] << endl;
            cout << "Created: " << acc.created_at << endl;
            cout << "----------------------------------------\n";
        }
    }
    
    void viewAllUsers() {
        displayHeader("ALL SYSTEM USERS");
        
        auto users = db.loadUsers();
        
        if (users.empty()) {
            cout << "No users in the system.\n";
            return;
        }
        
        for (const auto& user : users) {
            cout << "\nUser ID: " << user.id << endl;
            cout << "Username: " << user.username << endl;
            cout << "Email: " << user.email << endl;
            cout << "Role: " << user.role << endl;
            cout << "Status: " << (user.is_approved ? "Approved" : "Pending Approval") << endl;
            cout << "Joined: " << user.created_at << endl;
            cout << "----------------------------------------\n";
        }
    }
    
    void manageApprovals() {
        displayHeader("MANAGE PENDING APPROVALS");
        
        auto pending = auth.getPendingApprovals();
        
        if (pending.empty()) {
            cout << "No pending approvals.\n";
            return;
        }
        
        cout << "Pending Approvals:\n";
        for (const auto& user : pending) {
            cout << "\nUser ID: " << user.id << endl;
            cout << "Username: " << user.username << endl;
            cout << "Email: " << user.email << endl;
            cout << "Role: " << user.role << endl;
            cout << "Applied: " << user.created_at << endl;
            cout << "----------------------------------------\n";
        }
        
        cout << "\nEnter User ID to manage (0 to cancel): ";
        int userId;
        cin >> userId;
        
        if (userId == 0) return;
        
        cout << "1. Approve User\n";
        cout << "2. Reject User\n";
        cout << "3. Cancel\n";
        cout << "Choice: ";
        
        int choice;
        cin >> choice;
        
        if (choice == 1) {
            if (auth.approveUser(userId)) {
                cout << "User approved successfully!\n";
            } else {
                cout << "Failed to approve user.\n";
            }
        } else if (choice == 2) {
            if (auth.rejectUser(userId)) {
                cout << "User rejected and removed from system.\n";
            } else {
                cout << "Failed to reject user.\n";
            }
        }
    }
    
    void deposit() {
        displayHeader("CASH DEPOSIT");
        
        int accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        
        auto accounts = db.loadAccounts();
        bool found = false;
        
        for (auto& acc : accounts) {
            if (acc.account_number == accNo) {
                found = true;
                
                // For staff/customer, verify ownership or allow all
                if (currentUserRole == "customer" && acc.user_id != currentUserId) {
                    cout << "Access denied! This is not your account.\n";
                    return;
                }
                
                cout << "Account Holder: " << acc.name << endl;
                cout << "Current Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                cout << "Enter deposit amount: $";
                cin >> amount;
                
                if (amount <= 0) {
                    cout << "Invalid amount!\n";
                    return;
                }
                
                double oldBalance = acc.balance;
                acc.balance += amount;
                
                // Log transaction
                FileDatabase::Transaction trans;
                trans.id = db.getNextId("transaction");
                trans.account_number = accNo;
                trans.type = "DEPOSIT";
                trans.amount = amount;
                trans.balance_after = acc.balance;
                trans.timestamp = db.getCurrentTime();
                
                auto transactions = db.loadTransactions();
                transactions.push_back(trans);
                db.saveTransactions(transactions);
                
                cout << "\nDeposit successful!\n";
                cout << "Previous Balance: $" << oldBalance << endl;
                cout << "Amount Deposited: $" << amount << endl;
                cout << "New Balance: $" << acc.balance << endl;
                break;
            }
        }
        
        if (found) {
            db.saveAccounts(accounts);
        } else {
            cout << "Account not found!\n";
        }
    }
    
    void withdraw() {
        displayHeader("CASH WITHDRAWAL");
        
        int accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        
        auto accounts = db.loadAccounts();
        bool found = false;
        
        for (auto& acc : accounts) {
            if (acc.account_number == accNo) {
                found = true;
                
                // For staff/customer, verify ownership or allow all
                if (currentUserRole == "customer" && acc.user_id != currentUserId) {
                    cout << "Access denied! This is not your account.\n";
                    return;
                }
                
                cout << "Account Holder: " << acc.name << endl;
                cout << "Current Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                cout << "Enter withdrawal amount: $";
                cin >> amount;
                
                if (amount <= 0) {
                    cout << "Invalid amount!\n";
                    return;
                }
                
                if (amount > acc.balance) {
                    cout << "Insufficient funds!\n";
                    return;
                }
                
                double oldBalance = acc.balance;
                acc.balance -= amount;
                
                // Log transaction
                FileDatabase::Transaction trans;
                trans.id = db.getNextId("transaction");
                trans.account_number = accNo;
                trans.type = "WITHDRAWAL";
                trans.amount = -amount;
                trans.balance_after = acc.balance;
                trans.timestamp = db.getCurrentTime();
                
                auto transactions = db.loadTransactions();
                transactions.push_back(trans);
                db.saveTransactions(transactions);
                
                cout << "\nWithdrawal successful!\n";
                cout << "Previous Balance: $" << oldBalance << endl;
                cout << "Amount Withdrawn: $" << amount << endl;
                cout << "New Balance: $" << acc.balance << endl;
                break;
            }
        }
        
        if (found) {
            db.saveAccounts(accounts);
        } else {
            cout << "Account not found!\n";
        }
    }
    
    void viewBalance() {
        displayHeader("BALANCE INQUIRY");
        
        int accNo;
        cout << "Enter Account Number: ";
        cin >> accNo;
        
        auto accounts = db.loadAccounts();
        bool found = false;
        
        for (const auto& acc : accounts) {
            if (acc.account_number == accNo) {
                found = true;
                
                // For staff/customer, verify ownership or allow all
                if (currentUserRole == "customer" && acc.user_id != currentUserId) {
                    cout << "Access denied! This is not your account.\n";
                    return;
                }
                
                cout << "\nAccount Holder: " << acc.name << endl;
                cout << "Account Number: " << acc.account_number << endl;
                cout << "Account Type: " << acc.account_type << endl;
                cout << "Current Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                break;
            }
        }
        
        if (!found) {
            cout << "Account not found!\n";
        }
    }
    
    void atmWithdrawal() {
        displayHeader("ATM WITHDRAWAL");
        
        int accNo;
        string pin;
        double amount;
        
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter 4-digit PIN: ";
        cin >> pin;
        
        auto accounts = db.loadAccounts();
        bool found = false;
        
        for (auto& acc : accounts) {
            if (acc.account_number == accNo && acc.pin == pin && acc.user_id == currentUserId) {
                found = true;
                cout << "\nAccount Holder: " << acc.name << endl;
                cout << "Current Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                cout << "Enter withdrawal amount: $";
                cin >> amount;
                
                if (amount <= 0) {
                    cout << "Invalid amount!\n";
                    return;
                }
                
                if (amount > acc.balance) {
                    cout << "Insufficient funds!\n";
                    return;
                }
                
                double oldBalance = acc.balance;
                acc.balance -= amount;
                
                // Log transaction
                FileDatabase::Transaction trans;
                trans.id = db.getNextId("transaction");
                trans.account_number = accNo;
                trans.type = "ATM WITHDRAWAL";
                trans.amount = -amount;
                trans.balance_after = acc.balance;
                trans.timestamp = db.getCurrentTime();
                
                auto transactions = db.loadTransactions();
                transactions.push_back(trans);
                db.saveTransactions(transactions);
                
                cout << "\n========================================\n";
                cout << "     TRANSACTION SUCCESSFUL!\n";
                cout << "========================================\n";
                cout << "Amount Withdrawn: $" << fixed << setprecision(2) << amount << endl;
                cout << "Previous Balance: $" << oldBalance << endl;
                cout << "New Balance: $" << acc.balance << endl;
                cout << "========================================\n";
                cout << "Please take your cash from the dispenser.\n";
                break;
            }
        }
        
        if (found) {
            db.saveAccounts(accounts);
        } else {
            cout << "Invalid account number or PIN!\n";
        }
    }
    
    void atmWithdrawalPublic() {
        displayHeader("ATM SELF-SERVICE");
        
        cout << "NOTE: You must be a registered customer to use ATM.\n";
        
        int accNo;
        string pin;
        double amount;
        
        cout << "\nEnter Account Number: ";
        cin >> accNo;
        cout << "Enter 4-digit PIN: ";
        cin >> pin;
        
        auto accounts = db.loadAccounts();
        bool found = false;
        
        for (auto& acc : accounts) {
            if (acc.account_number == accNo && acc.pin == pin) {
                found = true;
                cout << "\nAccount Holder: " << acc.name << endl;
                cout << "Current Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                cout << "Enter withdrawal amount: $";
                cin >> amount;
                
                if (amount <= 0) {
                    cout << "Invalid amount!\n";
                    return;
                }
                
                if (amount > acc.balance) {
                    cout << "Insufficient funds!\n";
                    return;
                }
                
                double oldBalance = acc.balance;
                acc.balance -= amount;
                
                // Log transaction
                FileDatabase::Transaction trans;
                trans.id = db.getNextId("transaction");
                trans.account_number = accNo;
                trans.type = "ATM WITHDRAWAL (Public)";
                trans.amount = -amount;
                trans.balance_after = acc.balance;
                trans.timestamp = db.getCurrentTime();
                
                auto transactions = db.loadTransactions();
                transactions.push_back(trans);
                db.saveTransactions(transactions);
                
                cout << "\n========================================\n";
                cout << "     TRANSACTION SUCCESSFUL!\n";
                cout << "========================================\n";
                cout << "Amount Withdrawn: $" << fixed << setprecision(2) << amount << endl;
                cout << "Previous Balance: $" << oldBalance << endl;
                cout << "New Balance: $" << acc.balance << endl;
                cout << "========================================\n";
                cout << "Please take your cash from the dispenser.\n";
                break;
            }
        }
        
        if (found) {
            db.saveAccounts(accounts);
            waitForEnter();
        } else {
            cout << "Invalid account number or PIN!\n";
            waitForEnter();
        }
    }
    
    void viewTransactions() {
        displayHeader("TRANSACTION HISTORY");
        
        int accNo;
        cout << "Enter Account Number: ";
        cin >> accNo;
        
        // Verify access
        auto accounts = db.loadAccounts();
        bool access = false;
        
        for (const auto& acc : accounts) {
            if (acc.account_number == accNo) {
                if (currentUserRole == "customer" && acc.user_id != currentUserId) {
                    cout << "Access denied! This is not your account.\n";
                    return;
                }
                access = true;
                break;
            }
        }
        
        if (!access) {
            cout << "Account not found!\n";
            return;
        }
        
        auto transactions = db.loadTransactions();
        bool found = false;
        
        cout << "\nTransactions for Account #" << accNo << ":\n";
        cout << "========================================\n";
        
        for (const auto& trans : transactions) {
            if (trans.account_number == accNo) {
                found = true;
                cout << "\nTransaction ID: " << trans.id << endl;
                cout << "Type: " << trans.type << endl;
                cout << "Amount: $" << fixed << setprecision(2) << trans.amount << endl;
                cout << "Balance After: $" << fixed << setprecision(2) << trans.balance_after << endl;
                cout << "Time: " << trans.timestamp << endl;
                cout << "----------------------------------------\n";
            }
        }
        
        if (!found) {
            cout << "No transactions found for this account.\n";
        }
    }
    
    void viewAllTransactions() {
        displayHeader("ALL TRANSACTIONS");
        
        auto transactions = db.loadTransactions();
        auto accounts = db.loadAccounts();
        
        if (transactions.empty()) {
            cout << "No transactions in the system.\n";
            return;
        }
        
        // Create map for account holder names
        map<int, string> accountHolders;
        for (const auto& acc : accounts) {
            accountHolders[acc.account_number] = acc.name;
        }
        
        for (const auto& trans : transactions) {
            cout << "\nTransaction ID: " << trans.id << endl;
            cout << "Account #: " << trans.account_number << endl;
            cout << "Account Holder: " << accountHolders[trans.account_number] << endl;
            cout << "Type: " << trans.type << endl;
            cout << "Amount: $" << fixed << setprecision(2) << trans.amount << endl;
            cout << "Balance After: $" << fixed << setprecision(2) << trans.balance_after << endl;
            cout << "Time: " << trans.timestamp << endl;
            cout << "----------------------------------------\n";
        }
    }
    
    void searchAccount() {
        displayHeader("SEARCH ACCOUNT");
        
        int searchType;
        cout << "Search by:\n";
        cout << "1. Account Number\n";
        cout << "2. CNIC\n";
        cout << "3. Account Holder Name\n";
        cout << "Enter choice: ";
        cin >> searchType;
        
        auto accounts = db.loadAccounts();
        auto users = db.loadUsers();
        
        map<int, string> userNames;
        for (const auto& user : users) {
            userNames[user.id] = user.username;
        }
        
        bool found = false;
        
        if (searchType == 1) {
            int accNo;
            cout << "Enter Account Number: ";
            cin >> accNo;
            
            for (const auto& acc : accounts) {
                if (acc.account_number == accNo) {
                    found = true;
                    cout << "\n=== ACCOUNT FOUND ===\n";
                    cout << "Account Number: " << acc.account_number << endl;
                    cout << "Account Holder: " << acc.name << endl;
                    cout << "CNIC: " << acc.cnic << endl;
                    cout << "Account Type: " << acc.account_type << endl;
                    cout << "Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                    cout << "Owner: " << userNames[acc.user_id] << endl;
                    cout << "Created: " << acc.created_at << endl;
                    break;
                }
            }
        } else if (searchType == 2) {
            string cnic;
            cout << "Enter CNIC: ";
            cin >> cnic;
            
            for (const auto& acc : accounts) {
                if (acc.cnic == cnic) {
                    found = true;
                    cout << "\n=== ACCOUNT FOUND ===\n";
                    cout << "Account Number: " << acc.account_number << endl;
                    cout << "Account Holder: " << acc.name << endl;
                    cout << "CNIC: " << acc.cnic << endl;
                    cout << "Account Type: " << acc.account_type << endl;
                    cout << "Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                    cout << "Owner: " << userNames[acc.user_id] << endl;
                    cout << "Created: " << acc.created_at << endl;
                    break;
                }
            }
        } else if (searchType == 3) {
            string name;
            cout << "Enter Account Holder Name: ";
            cin.ignore();
            getline(cin, name);
            
            for (const auto& acc : accounts) {
                if (acc.name.find(name) != string::npos) {
                    found = true;
                    cout << "\n=== ACCOUNT FOUND ===\n";
                    cout << "Account Number: " << acc.account_number << endl;
                    cout << "Account Holder: " << acc.name << endl;
                    cout << "CNIC: " << acc.cnic << endl;
                    cout << "Account Type: " << acc.account_type << endl;
                    cout << "Balance: $" << fixed << setprecision(2) << acc.balance << endl;
                    cout << "Owner: " << userNames[acc.user_id] << endl;
                    cout << "Created: " << acc.created_at << endl;
                    cout << "----------------------------------------\n";
                }
            }
        } else {
            cout << "Invalid choice!\n";
            return;
        }
        
        if (!found) {
            cout << "No accounts found.\n";
        }
    }
    
    void deleteAccount() {
        displayHeader("DELETE ACCOUNT");
        
        int accNo;
        cout << "Enter Account Number to delete: ";
        cin >> accNo;
        
        char confirm;
        cout << "Are you sure you want to delete account " << accNo << "? (y/n): ";
        cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            auto accounts = db.loadAccounts();
            auto newAccounts = vector<FileDatabase::Account>();
            bool deleted = false;
            
            for (const auto& acc : accounts) {
                if (acc.account_number == accNo) {
                    cout << "Deleted account: " << acc.name << " (Balance: $" 
                         << fixed << setprecision(2) << acc.balance << ")\n";
                    deleted = true;
                } else {
                    newAccounts.push_back(acc);
                }
            }
            
            if (deleted) {
                db.saveAccounts(newAccounts);
                cout << "Account deleted successfully!\n";
            } else {
                cout << "Account not found!\n";
            }
        } else {
            cout << "Deletion cancelled.\n";
        }
    }
    
    void createStaffUser() {
        displayHeader("CREATE NEW STAFF USER");
        
        string username, password, email;
        
        cout << "Enter Username: ";
        cin >> username;
        
        // Check if username exists
        auto users = db.loadUsers();
        for (const auto& user : users) {
            if (user.username == username) {
                cout << "Username already exists!\n";
                return;
            }
        }
        
        cout << "Enter Password: ";
        password = auth.getMaskedPassword();
        
        cout << "Enter Email: ";
        cin >> email;
        
        // Create new staff user
        FileDatabase::User newUser;
        newUser.id = db.getNextId("user");
        newUser.username = username;
        newUser.password = password;
        newUser.email = email;
        newUser.role = "staff";
        newUser.created_at = db.getCurrentTime();
        newUser.is_approved = true; // Created by admin, so auto-approved
        
        users.push_back(newUser);
        db.saveUsers(users);
        
        cout << "\nStaff user created successfully!\n";
        cout << "Username: " << username << endl;
        cout << "User ID: " << newUser.id << endl;
        cout << "Role: Staff\n";
        cout << "Status: Approved (Auto)\n";
    }
    
    // ==================== LIBRARY SYSTEM ====================
    void libraryMenu() {
        while (true) {
            displayHeader("LIBRARY MANAGEMENT SYSTEM");
            
            if (currentUserRole == "admin" || currentUserRole == "staff") {
                cout << "1. Add New Book\n";
                cout << "2. View All Books\n";
                cout << "3. Issue Book\n";
                cout << "4. Return Book\n";
                cout << "5. Search Book\n";
                cout << "6. Back to Dashboard\n";
            } else {
                cout << "1. View Available Books\n";
                cout << "2. Search Book\n";
                cout << "3. Back to Dashboard\n";
            }
            cout << "Enter choice: ";
            
            int choice;
            cin >> choice;
            
            if (currentUserRole == "admin" || currentUserRole == "staff") {
                switch (choice) {
                    case 1: addBook(); waitForEnter(); break;
                    case 2: viewBooks(); waitForEnter(); break;
                    case 3: issueBook(); waitForEnter(); break;
                    case 4: returnBook(); waitForEnter(); break;
                    case 5: searchBook(); waitForEnter(); break;
                    case 6: return;
                    default: cout << "Invalid choice!\n"; waitForEnter();
                }
            } else {
                switch (choice) {
                    case 1: viewBooks(); waitForEnter(); break;
                    case 2: searchBook(); waitForEnter(); break;
                    case 3: return;
                    default: cout << "Invalid choice!\n"; waitForEnter();
                }
            }
        }
    }
    
    void addBook() {
        displayHeader("ADD NEW BOOK");
        
        string title, author;
        cin.ignore();
        cout << "Enter Book Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);
        
        FileDatabase::Book newBook;
        newBook.id = db.getNextId("book");
        newBook.title = title;
        newBook.author = author;
        newBook.is_available = true;
        newBook.issued_to = "";
        newBook.issued_email = "";
        newBook.issue_date = "";
        
        auto books = db.loadBooks();
        books.push_back(newBook);
        db.saveBooks(books);
        
        cout << "\nBook added successfully!\n";
        cout << "Book ID: " << newBook.id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
    }
    
    void viewBooks() {
        displayHeader("LIBRARY CATALOG");
        
        auto books = db.loadBooks();
        
        if (books.empty()) {
            cout << "No books in the library.\n";
            return;
        }
        
        for (const auto& book : books) {
            cout << "\nBook ID: " << book.id << endl;
            cout << "Title: " << book.title << endl;
            cout << "Author: " << book.author << endl;
            if (book.is_available) {
                cout << "Status: AVAILABLE\n";
            } else {
                cout << "Status: ISSUED to " << book.issued_to << endl;
                if (!book.issued_email.empty()) {
                    cout << "Email: " << book.issued_email << endl;
                }
                if (!book.issue_date.empty()) {
                    cout << "Issue Date: " << book.issue_date << endl;
                }
            }
            cout << "----------------------------------------\n";
        }
    }
    
    void issueBook() {
        displayHeader("ISSUE BOOK");
        
        int bookId;
        string name, email;
        cout << "Enter Book ID: ";
        cin >> bookId;
        cin.ignore();
        cout << "Enter Borrower Name: ";
        getline(cin, name);
        cout << "Enter Borrower Email: ";
        getline(cin, email);
        
        auto books = db.loadBooks();
        bool found = false;
        
        for (auto& book : books) {
            if (book.id == bookId && book.is_available) {
                found = true;
                book.is_available = false;
                book.issued_to = name;
                book.issued_email = email;
                book.issue_date = db.getCurrentTime();
                
                cout << "\nBook issued successfully!\n";
                cout << "Book: " << book.title << endl;
                cout << "Issued to: " << name << endl;
                cout << "Email: " << email << endl;
                break;
            }
        }
        
        if (found) {
            db.saveBooks(books);
        } else {
            cout << "Book not available or invalid Book ID!\n";
        }
    }
    
    void returnBook() {
        displayHeader("RETURN BOOK");
        
        int bookId;
        cout << "Enter Book ID: ";
        cin >> bookId;
        
        auto books = db.loadBooks();
        bool found = false;
        
        for (auto& book : books) {
            if (book.id == bookId && !book.is_available) {
                found = true;
                string borrower = book.issued_to;
                book.is_available = true;
                book.issued_to = "";
                book.issued_email = "";
                book.issue_date = "";
                
                cout << "\nBook returned successfully!\n";
                cout << "Book: " << book.title << endl;
                cout << "Returned by: " << borrower << endl;
                break;
            }
        }
        
        if (found) {
            db.saveBooks(books);
        } else {
            cout << "Book was not issued or invalid Book ID!\n";
        }
    }
    
    void searchBook() {
        displayHeader("SEARCH BOOK");
        
        string keyword;
        cout << "Enter search keyword (title or author): ";
        cin.ignore();
        getline(cin, keyword);
        
        auto books = db.loadBooks();
        bool found = false;
        
        cout << "\nSearch Results for '" << keyword << "':\n";
        cout << "========================================\n";
        
        for (const auto& book : books) {
            if (book.title.find(keyword) != string::npos || book.author.find(keyword) != string::npos) {
                found = true;
                cout << "\nBook ID: " << book.id << endl;
                cout << "Title: " << book.title << endl;
                cout << "Author: " << book.author << endl;
                cout << "Status: " << (book.is_available ? "Available" : "Issued") << endl;
                if (!book.is_available) {
                    cout << "Issued to: " << book.issued_to << endl;
                }
                cout << "----------------------------------------\n";
            }
        }
        
        if (!found) {
            cout << "No books found matching your search.\n";
        }
    }
};

// ==================== MAIN FUNCTION ====================
int main() {
    // Set console output formatting
    cout << fixed << setprecision(2);
    
    cout << "Initializing Money Maze Financial System...\n";
    
    BankingSystem system;
    system.mainMenu();
    
    return 0;
}
