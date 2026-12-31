#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Base class demonstrating Encapsulation, Abstraction, Inheritance & Polymorphism
class User {
protected:
    string username;
    string role;

public:
    User(const string& username, const string& role)
        : username(username), role(role) {}

    virtual ~User() {}

    string getUsername() const { return username; }
    string getRole() const { return role; }

    virtual void showMenu() const = 0;
};

class Player : public User {
public:
    explicit Player(const string& username) : User(username, "PLAYER") {}

    void showMenu() const override {
        cout << "\n========== PLAYER MENU (" << username << ") ==========\n";
        cout << "1. Start Quiz\n";
        cout << "2. View Top 10 Leaderboard\n";
        cout << "3. Search Player Scores (Binary Search)\n";
        cout << "4. Logout\n";
        cout << "==========================================\n";
    }
};

class Admin : public User {
public:
    explicit Admin(const string& username) : User(username, "ADMIN") {}

    void showMenu() const override {
        cout << "\n========== ADMIN MENU (" << username << ") ==========\n";
        cout << "1. View All Questions (BST Inorder)\n";
        cout << "2. Add New Question (BST Insert)\n";
        cout << "3. Delete Question by ID (BST Delete)\n";
        cout << "4. Search Question by ID (BST Search)\n";
        cout << "5. View Top 10 Leaderboard (Max-Heap)\n";
        cout << "6. Search Player Scores (Binary Search)\n";
        cout << "7. Logout\n";
        cout << "=========================================\n";
    }
};

struct UserRecord {
    string username;
    string password;
    string role;
};

// Custom Hash Table with Separate Chaining
class UserManager {
private:
    static const int TABLE_SIZE = 17;

    struct HashNode {
        UserRecord record;
        HashNode* next;

        explicit HashNode(const UserRecord& r) : record(r), next(nullptr) {}
    };

    HashNode* buckets[TABLE_SIZE];

    int hashFunction(const string& key) const {
        unsigned long hash = 5381;
        for (size_t i = 0; i < key.size(); i++) {
            hash = ((hash << 5) + hash) + static_cast<unsigned char>(key[i]);
        }
        return static_cast<int>(hash % TABLE_SIZE);
    }

    UserRecord* findRecord(const string& username) const {
        int idx = hashFunction(username);
        HashNode* curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->record.username == username) {
                return &(curr->record);
            }
            curr = curr->next;
        }
        return nullptr;
    }

public:
    UserManager() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            buckets[i] = nullptr;
        }
    }

    ~UserManager() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* curr = buckets[i];
            while (curr != nullptr) {
                HashNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
            buckets[i] = nullptr;
        }
    }

    bool loadUser(const string& username, const string& password, const string& role) {
        if (username.empty() || password.empty() || findRecord(username) != nullptr) {
            return false;
        }
        UserRecord r;
        r.username = username;
        r.password = password;
        r.role = (role == "ADMIN") ? "ADMIN" : "PLAYER";

        int idx = hashFunction(username);
        HashNode* node = new HashNode(r);
        node->next = buckets[idx];
        buckets[idx] = node;
        return true;
    }

    bool registerPlayer(const string& username, const string& password) {
        return loadUser(username, password, "PLAYER");
    }

    bool userExists(const string& username) const {
        return findRecord(username) != nullptr;
    }

    // Returns dynamically allocated Player or Admin (caller must delete)
    User* login(const string& username, const string& password) const {
        UserRecord* rec = findRecord(username);
        if (rec == nullptr || rec->password != password) {
            return nullptr;
        }
        if (rec->role == "ADMIN") {
            return new Admin(rec->username);
        }
        return new Player(rec->username);
    }

    vector<UserRecord> getAllUsers() const {
        vector<UserRecord> list;
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* curr = buckets[i];
            while (curr != nullptr) {
                list.push_back(curr->record);
                curr = curr->next;
            }
        }
        return list;
    }
};

#endif
