#ifndef QUIZENGINE_H
#define QUIZENGINE_H

#include <cctype>
#include <iomanip>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <vector>
#include "Question.h"

using namespace std;

struct AnswerRecord {
    int questionId;
    string questionText;
    char playerAnswer;
    char correctAnswer;
    string status;
};

class QuizEngine {
private:
    queue<Question> questionQueue;
    stack<AnswerRecord> answerHistory;
    int score;
    int totalQuestions;
    int correctCount;
    int wrongCount;
    int skippedCount;

public:
    QuizEngine() {
        reset();
    }

    void reset() {
        while (!questionQueue.empty()) {
            questionQueue.pop();
        }
        while (!answerHistory.empty()) {
            answerHistory.pop();
        }
        score = 0;
        totalQuestions = 0;
        correctCount = 0;
        wrongCount = 0;
        skippedCount = 0;
    }

    void loadQuestions(vector<Question> questions) {
        reset();
        for (size_t i = 0; i < questions.size(); i++) {
            questionQueue.push(questions[i]);
        }
        totalQuestions = static_cast<int>(questions.size());
    }

    bool hasNextQuestion() {
        return !questionQueue.empty();
    }

    void askNextQuestion() {
        if (questionQueue.empty()) {
            return;
        }

        Question current = questionQueue.front();
        questionQueue.pop();

        current.display();

        char answer;
        cout << "Your answer (A-D, S to skip): ";
        cin >> answer;
        answer = toupper(answer);

        while (answer != 'A' && answer != 'B' && answer != 'C' &&
               answer != 'D' && answer != 'S') {
            cout << "Invalid input. Enter A, B, C, D or S: ";
            cin >> answer;
            answer = toupper(answer);
        }

        AnswerRecord record;
        record.questionId = current.getId();
        record.questionText = current.getText();
        record.playerAnswer = answer;
        record.correctAnswer = current.getCorrectOption();

        if (answer == 'S') {
            skippedCount++;
            record.status = "Skipped";
            cout << "Skipped. Correct answer was "
                 << current.getCorrectOption() << endl;
        } else if (answer == current.getCorrectOption()) {
            correctCount++;
            score += 10;
            record.status = "Correct";
            cout << "Correct! +10" << endl;
        } else {
            wrongCount++;
            record.status = "Wrong";
            cout << "Wrong. Correct answer was "
                 << current.getCorrectOption() << endl;
        }

        answerHistory.push(record);
        cout << endl;
    }

    void showResult() {
        int maxScore = totalQuestions * 10;
        double percentage = 0.0;
        if (totalQuestions > 0) {
            percentage = (static_cast<double>(correctCount) / totalQuestions) * 100.0;
        }

        cout << "========== QUIZ RESULT ==========" << endl;
        cout << "Total Questions : " << totalQuestions << endl;
        cout << "Correct         : " << correctCount << endl;
        cout << "Wrong           : " << wrongCount << endl;
        cout << "Skipped         : " << skippedCount << endl;
        cout << "Score           : " << score << " / " << maxScore << endl;
        cout << fixed << setprecision(1);
        cout << "Percentage      : " << percentage << "%" << endl;

        if (percentage >= 80.0) {
            cout << "Performance     : Excellent!" << endl;
        } else if (percentage >= 50.0) {
            cout << "Performance     : Good Job!" << endl;
        } else {
            cout << "Performance     : Keep Practicing!" << endl;
        }
        cout << "=================================" << endl;
    }

    void reviewAnswers() {
        if (answerHistory.empty()) {
            cout << "No answers to review yet." << endl;
            return;
        }

        stack<AnswerRecord> temp = answerHistory;
        cout << "\n===== ANSWER REVIEW (Last to First - Stack LIFO) =====" << endl;
        while (!temp.empty()) {
            AnswerRecord r = temp.top();
            temp.pop();
            cout << "[Q" << r.questionId << "] " << r.questionText << endl;
            cout << "   Your Answer: " << r.playerAnswer
                 << " | Correct: " << r.correctAnswer
                 << " | Status: " << r.status << endl;
        }
        cout << "======================================================" << endl;
    }

    int getScore() { return score; }
    int getTotalQuestions() { return totalQuestions; }
    int getCorrectCount() { return correctCount; }
    int getWrongCount() { return wrongCount; }
    int getSkippedCount() { return skippedCount; }
};

#endif