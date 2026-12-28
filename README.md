# 💍 Marriage Registration System

A console-based C++ application that manages eligibility records for marriage registration, built to demonstrate core **Data Structures and Algorithms** — queues, sorting, searching, and linked lists — with persistent file storage.

## 📚 Course
CSE 204 – Data Structure and Algorithm Sessional I
CSE, Level 2, Term 2

## 🧩 Features

- **Array-based Queue** — stores ages, with custom `enque`, positional insert (`ins`), and positional delete (`deque`)
- **Bubble Sort** — sorts the age queue
- **Binary Search** — searches for a specific age in the sorted queue
- **KMP String Matching** — verifies user identity by matching entered ID against stored ID
- **Singly Linked List** — stores names of people eligible for marriage (age ≥ 18)
- **File I/O** — all data (ID, queue, eligible count, linked list) persists to `marriage_data.txt` and auto-loads on startup

## 🚀 How to Run

```bash
g++ -o marriagereg Marriage_Registration.cpp
./marriagereg
```

1. Use **Input ID** to register/verify your identity.
2. Use **Input Ages** to add ages to the queue.
3. Use **Edit** to update an age at a specific position (requires re-entering your ID, matched via KMP).
4. Use **Initiate Sort** to bubble-sort the age queue.
5. Use **Put Condition** to filter out under-18 entries and view those eligible.
6. Use **Linked List Name** to record names of eligible individuals.
7. Use **Print Linked List** to view them.
8. **Exit** saves all data before quitting.

## 🛠️ Tech Stack

- C++ (`<fstream>` for persistence, custom array-based queue and linked list)

## 👤 Author

**Md. Manam Shafil Khan**
[GitHub](https://github.com/Md-Manam-Khan)"# Marriage-Registration" 
