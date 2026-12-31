#ifndef QUESTION_H
#define QUESTION_H

#include <iostream>
#include <string>

using namespace std;

class Question {
private:
    int id;
    string category;
    string difficulty;
    string text;
    string options[4];
    char correctOption;

public:
    Question() {
        id = 0;
        category = "";
        difficulty = "";
        text = "";
        for (int i = 0; i < 4; i++) {
            options[i] = "";
        }
        correctOption = 'A';
    }

    Question(int id, string category, string difficulty, string text,
             string opts[], char correct) {
        this->id = id;
        this->category = category;
        this->difficulty = difficulty;
        this->text = text;
        for (int i = 0; i < 4; i++) {
            options[i] = opts[i];
        }
        correctOption = correct;
    }

    int getId() const { return id; }
    string getCategory() const { return category; }
    string getDifficulty() const { return difficulty; }
    string getText() const { return text; }
    string getOption(int index) const {
        if (index >= 0 && index < 4) {
            return options[index];
        }
        return "";
    }
    char getCorrectOption() const { return correctOption; }

    void display() const {
        cout << "[ID: " << id << " | " << category << " | " << difficulty << "]\n";
        cout << text << endl;
        cout << "A. " << options[0] << endl;
        cout << "B. " << options[1] << endl;
        cout << "C. " << options[2] << endl;
        cout << "D. " << options[3] << endl;
    }
};

#endif
