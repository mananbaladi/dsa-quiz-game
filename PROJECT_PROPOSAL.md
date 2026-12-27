# Data Structure and Algorithms Lab — Project Proposal

**Shaheed Zulfikar Ali Bhutto Institute of Science & Technology (SZABIST-ISB)**  
**Department of Robotics & Artificial Intelligence**  
**Course:** Lab AI (Data Structure and Algorithms Lab) — `BS(AI)-3A`

## Project Title: Quiz Game

**Last Date of Submission:** Oct 23, 2026  
**Submitted To:** Muhammad Waleed

### Group Members

| Serial Number | Registration Number | Name |
| :---: | :---: | :--- |
| 1 | 25108324 | Muhammad Talal Khalid |
| 2 | 25108312 | Manan |
| 3 | 25108307 | Inam Pasha |
| 4 | 25108320 | Rehan Khan |
| 5 | 25108334 | Shehryar Ali |

---

## 1. Introduction

The Quiz Game is a simple, menu-free C++ console application that asks the player a set of multiple-choice questions. The player selects an answer from A to D. The program checks the answer, updates the score, and displays the final result and percentage.

## 2. Problem Statement

Checking quiz answers manually can take time. This program automates question display, answer checking, and score calculation in a simple and interactive way.

## 3. Objectives

- Create a working multiple-choice quiz in C++.
- Accept and validate the player's answer.
- Check answers and calculate the final score.
- Display the percentage and performance message.
- Organize the program using functions, classes, objects, and a vector of questions.

## 4. Main Features

- Five built-in multiple-choice questions.
- Input validation for options A, B, C, and D.
- Immediate feedback after each answer.
- Automatic calculation of correct answers, wrong answers, and percentage.
- Option to play another round.

## 5. Object-Oriented Design (OOP)

The Quiz Game project uses Object-Oriented Programming (OOP) concepts to organize the program into classes and objects. The main classes are `Question` and `QuizGame`.

### 1. Classes

- **`Question` Class:** Stores the question text, four answer options, and the correct answer. It also contains functions to display a question and check the player's answer.
- **`QuizGame` Class:** Manages the quiz questions, player score, quiz execution, and final result.

### 2. Objects

- An object of the `QuizGame` class is created in the `main()` function to run the game.
- `Question` objects are created to store individual multiple-choice questions.

### 3. Encapsulation

- The `QuizGame` class contains private data members, such as the questions vector and score.
- The class's public functions manage the quiz operations and control access to its internal data.

### 4. Abstraction

- The `QuizGame` class provides functions such as `playQuiz()`, `showResult()`, and `shuffleQuestions()` to perform specific tasks.
- These functions simplify the program's operation by separating the main quiz logic into manageable parts.

## 6. Requirements

- **Hardware:** Any computer capable of running a C++ program.
- **Software:** A C++ compiler supporting C++11, such as `g++`, Code::Blocks, or Visual Studio.

## 7. Program Logic

1. Create the `QuizGame` object and load the questions.
2. Display each question and its four options.
3. Read the player's choice and accept only A, B, C, or D.
4. Compare the choice with the correct option and update the score.
5. After all questions, calculate and display the result.
6. Ask the player whether to play again.

## 8. Data Structures and Algorithms (DSA)

The Quiz Game project uses a data structure and algorithms to store questions, randomize their order, validate answers, and calculate the player's score.

### A. Data Structures

#### 1. Vector

- A vector is used to store all quiz questions.
- Each element of the vector is a `Question` object containing the question text, four options, and the correct answer.
- The vector allows the program to access questions using their indexes and process them through a loop.

**Why it is used:** It provides a convenient way to store and access multiple questions in the quiz.

### B. Algorithms

#### 1. Random Shuffling Algorithm

- The `shuffleQuestions()` function changes the order of questions randomly.
- It uses a loop and random indexes to swap questions in the vector.
- This makes the quiz appear in a different order when played again.

**Why it is used:** It makes the game more interesting by changing the question order.

#### 2. Sequential Traversal

- A `for` loop visits each question in the vector one by one.
- The program displays each question and accepts the player's answer.

**Why it is used:** It ensures that all stored questions are presented during a round.

#### 3. Answer-Checking Algorithm

- The program compares the player's selected option with the correct answer.
- If the answer matches, the score increases by one. Otherwise, the program displays the correct option.

**Why it is used:** It automatically checks answers and maintains the player's score.

#### 4. Input Validation Algorithm

- A `while` loop checks whether the player's input is A, B, C, or D.
- If the input is invalid, the program asks the player to enter a valid option.

**Why it is used:** It prevents invalid choices from being accepted as quiz answers.

#### 5. Score and Percentage Calculation

- The program counts correct answers and calculates the percentage using the total number of questions.
- It also calculates the number of wrong answers and displays a performance message.

**Why it is used:** It provides the player with an automatic summary of quiz performance.

## 9. Conclusion

This project provides a small but complete quiz application. Its implementation uses basic input/output, conditions, loops, functions, classes, objects, and a vector to store questions. The program is intentionally kept straightforward so it can be understood, tested, and extended.

---

## Code Verification

Compiled successfully with:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic
```
