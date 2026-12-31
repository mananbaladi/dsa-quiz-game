#ifndef QUESTIONBANK_H
#define QUESTIONBANK_H

#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include "Question.h"

using namespace std;

class QuestionBank {
private:
    struct BSTNode {
        Question data;
        BSTNode* left;
        BSTNode* right;

        explicit BSTNode(const Question& q) : data(q), left(nullptr), right(nullptr) {}
    };

    BSTNode* root;

    static string toLowerStr(const string& s) {
        string result = s;
        for (size_t i = 0; i < result.size(); i++) {
            result[i] = static_cast<char>(tolower(static_cast<unsigned char>(result[i])));
        }
        return result;
    }

    BSTNode* insertHelper(BSTNode* node, const Question& q, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new BSTNode(q);
        }
        if (q.getId() < node->data.getId()) {
            node->left = insertHelper(node->left, q, inserted);
        } else if (q.getId() > node->data.getId()) {
            node->right = insertHelper(node->right, q, inserted);
        } else {
            inserted = false; // Duplicate ID
        }
        return node;
    }

    BSTNode* findMin(BSTNode* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    BSTNode* removeHelper(BSTNode* node, int id, bool& removed) {
        if (node == nullptr) {
            return nullptr;
        }
        if (id < node->data.getId()) {
            node->left = removeHelper(node->left, id, removed);
        } else if (id > node->data.getId()) {
            node->right = removeHelper(node->right, id, removed);
        } else {
            removed = true;
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* successor = findMin(node->right);
            node->data = successor->data;
            bool dummy = false;
            node->right = removeHelper(node->right, successor->data.getId(), dummy);
        }
        return node;
    }

    BSTNode* searchHelper(BSTNode* node, int id) const {
        if (node == nullptr || node->data.getId() == id) {
            return node;
        }
        if (id < node->data.getId()) {
            return searchHelper(node->left, id);
        }
        return searchHelper(node->right, id);
    }

    void inorderCollect(BSTNode* node, vector<Question>& out) const {
        if (node == nullptr) {
            return;
        }
        inorderCollect(node->left, out);
        out.push_back(node->data);
        inorderCollect(node->right, out);
    }

    void inorderFilter(BSTNode* node, const string& catLower,
                       const string& diffLower, vector<Question>& out) const {
        if (node == nullptr) {
            return;
        }
        inorderFilter(node->left, catLower, diffLower, out);
        bool catMatch = (catLower == "all" || toLowerStr(node->data.getCategory()) == catLower);
        bool diffMatch = (diffLower == "all" || toLowerStr(node->data.getDifficulty()) == diffLower);
        if (catMatch && diffMatch) {
            out.push_back(node->data);
        }
        inorderFilter(node->right, catLower, diffLower, out);
    }

    void deleteTree(BSTNode* node) {
        if (node == nullptr) {
            return;
        }
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

    int countNodes(BSTNode* node) const {
        if (node == nullptr) {
            return 0;
        }
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

public:
    QuestionBank() : root(nullptr) {}

    ~QuestionBank() {
        deleteTree(root);
    }

    bool insert(const Question& q) {
        bool inserted = false;
        root = insertHelper(root, q, inserted);
        return inserted;
    }

    bool remove(int id) {
        bool removed = false;
        root = removeHelper(root, id, removed);
        return removed;
    }

    Question* search(int id) const {
        BSTNode* found = searchHelper(root, id);
        if (found == nullptr) {
            return nullptr;
        }
        return &(found->data);
    }

    int size() const {
        return countNodes(root);
    }

    vector<Question> getAllQuestions() const {
        vector<Question> list;
        inorderCollect(root, list);
        return list;
    }

    vector<Question> getQuestions(const string& category, const string& difficulty) const {
        vector<Question> list;
        inorderFilter(root, toLowerStr(category), toLowerStr(difficulty), list);
        return list;
    }

    vector<string> getCategories() const {
        vector<Question> all = getAllQuestions();
        vector<string> cats;
        for (size_t i = 0; i < all.size(); i++) {
            string c = all[i].getCategory();
            bool exists = false;
            for (size_t j = 0; j < cats.size(); j++) {
                if (toLowerStr(cats[j]) == toLowerStr(c)) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                cats.push_back(c);
            }
        }
        return cats;
    }

    void displayAll() const {
        vector<Question> all = getAllQuestions();
        if (all.empty()) {
            cout << "Question bank is empty.\n";
            return;
        }
        cout << "\n===== QUESTION BANK (BST Inorder - " << all.size() << " Questions) =====\n";
        for (size_t i = 0; i < all.size(); i++) {
            all[i].display();
            cout << "Correct Option: " << all[i].getCorrectOption() << "\n";
            cout << "---------------------------------------------------\n";
        }
    }
};

#endif
