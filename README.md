# Quiz Game — DSA Lab Project

A menu-free C++ console application developed for the **Data Structures and Algorithms Lab** (`BS(AI)-3A`) at **Shaheed Zulfikar Ali Bhutto Institute of Science & Technology (SZABIST-ISB)**, Department of Robotics & Artificial Intelligence.

> **Repository Status:** Initial setup phase. Per course requirements, the `main` branch currently contains **only** `README.md` and `PROJECT_PROPOSAL.md`. No source code or implementation has been added to `main`.

## Project Overview

The Quiz Game presents a set of built-in multiple-choice questions (`A`–`D`), validates player input, shuffles question order between rounds, tracks correct and wrong answers, calculates the final percentage with a performance message, and offers the option to play again.

- **Proposal Document:** [PROJECT_PROPOSAL.md](./PROJECT_PROPOSAL.md)
- **Language & Standard:** C++ (`g++ -std=c++11 -Wall -Wextra -pedantic`)
- **Core Concepts:** Object-Oriented Programming (`Question` and `QuizGame` classes), `std::vector`, random shuffling, sequential traversal, input validation, answer checking, and score/percentage calculation
- **Submitted To:** Muhammad Waleed (`@mwaleed-39`)
- **Proposal Submission Date:** October 23, 2026

## Team Members

| S. No. | Registration No. | Name | GitHub Username |
| :---: | :---: | :--- | :--- |
| 1 | `25108324` | Muhammad Talal Khalid | *TBD* |
| 2 | `25108312` | Manan | `@mananbaladi` |
| 3 | `25108307` | Inam Pasha | *TBD* |
| 4 | `25108320` | Rehan Khan | *TBD* |
| 5 | `25108334` | Shehryar Ali | *TBD* |

## Branching & Pull Request Workflow

To keep each member's individual contributions clearly trackable:

1. **Keep `main` clean initially:** Only `README.md` and `PROJECT_PROPOSAL.md` live on `main` at the start of the project. Do **not** push source code directly to `main`.
2. **Create a personal feature branch:** Each team member must branch off `main` for their assigned task:
   ```bash
   git checkout main
   git pull origin main
   git checkout -b feature/<your-name>-<task>
   ```
3. **Commit and push your work:** Commit your changes regularly to your own feature branch and push it to GitHub:
   ```bash
   git add .
   git commit -m "Describe your change"
   git push -u origin feature/<your-name>-<task>
   ```
4. **Open a Pull Request (PR):** Once your task is complete, open a PR targeting `main` with a clear summary of your contribution and how you tested it (`g++ -std=c++11 -Wall -Wextra -pedantic`).
5. **Review and designated merge:** After all PRs have been reviewed and approved, **only one designated team member** merges the approved PRs into `main`.
