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

    int getId() { return id; }
    string getCategory() { return category; }
    string getDifficulty() { return difficulty; }
    string getText() { return text; }
    char getCorrectOption() { return correctOption; }

    void display() {
        cout << text << endl;
        cout << "A. " << options[0] << endl;
        cout << "B. " << options[1] << endl;
        cout << "C. " << options[2] << endl;
        cout << "D. " << options[3] << endl;
    }
};

#endif
