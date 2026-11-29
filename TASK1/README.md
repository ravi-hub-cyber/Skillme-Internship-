# DataVault: A Simple In-Memory Database Engine

## 📌 Project Overview

DataVault is a beginner-level, command-line-based database engine developed using C++ as part of my **Week 1 DSA Internship at SkillMe**.

The project demonstrates the basic working principles of a database table by storing records in memory using `std::vector` and `std::map`.

It provides a simple command interface that allows users to insert records, view stored records, access command instructions, and exit the application.

## 🎯 Objectives

- Understand basic database table representation.
- Implement record storage using C++ STL containers.
- Learn command parsing and string manipulation.
- Handle invalid commands and malformed inputs.
- Build a simple interactive command-line application.

## ✨ Features

1. **INSERT:** Insert new records using key-value pairs.
2. **SELECT ALL:** Display all stored records in a formatted table.
3. **HELP:** Display all supported commands.
4. **QUIT:** Exit the application safely.
5. **Input Validation:** Detect invalid key-value formats, duplicate fields, and missing required fields.
6. **Flexible Records:** Support additional key-value fields beyond the required name and age fields.

## 🛠️ Technologies Used

- **Language:** C++
- **Data Structures:** `std::vector` and `std::map`
- **Libraries:** iostream, sstream, map, string, vector, iomanip
- **IDE:** Visual Studio Code
- **Version Control:** Git and GitHub

## 📂 Project Structure

```text
Skillme Internship/
│
├── Task1.cpp
└── README.md
```

## ⚙️ Installation and Execution

### Prerequisites

- C++ compiler (GCC/MinGW)
- Visual Studio Code or another C++ IDE

### 3. Compile the Program

```bash
g++ main.cpp -o Task1
```

### 4. Run the Program

**Windows:**

```bash
Task1.exe
```

**Linux:**

```bash
./Task1
```

## 💻 Available Commands

| Command                   | Description             |
| ------------------------- | ----------------------- |
| `INSERT name=Ravi age=21` | Insert a new record     |
| `SELECT ALL`              | Display all records     |
| `HELP`                    | Show available commands |
| `QUIT`                    | Exit the application    |

## 🖥️ Sample Output

```text
================================
       TINY DATABASE SYSTEM
================================

Type HELP to see available commands.

Enter Command: INSERT name=Ravi age=21
Record inserted successfully!

Enter Command: INSERT name=Arijit age=21
Record inserted successfully!

Enter Command: SELECT ALL

===== ALL RECORDS =====
NAME          AGE
------------------------
Ravi          21
Arijit        21

Enter Command: INSERT name=Samir
Error: Name and age are required!

Enter Command: insert name=Samir age=20
Invalid command! Type HELP for assistance.

Enter Command: INSERT name=Samir age=20
Record inserted successfully!

Enter Command: SELECT ALL

===== ALL RECORDS =====
NAME          AGE
------------------------
Ravi          21
Arijit        21
Samir         20

Enter Command: QUIT
Exiting Database System...
```

## 🧠 Learning Outcomes

Through this project, I gained practical experience in:

- Using `std::vector` and `std::map` for record management.
- Understanding command parsing using `std::istringstream`.
- Extracting key-value pairs from user input.
- Implementing input validation and error handling.
- Organizing C++ programs using functions.
- Formatting console output using `iomanip`.
- Applying programming logic to simulate basic database operations.

## 🔮 Future Improvements

- Implement record searching.
- Add record updating functionality.
- Implement record deletion.
- Add file handling for permanent data storage.
- Improve command parsing and input flexibility.

## 👨‍💻 Author

**Ravi Shankar Lahiri**

B.Tech – Computer Science and Engineering
Haldia Institute of Technology

**Internship:** SkillMe – C/C++/DSA Internship

**Project:** DataVault – A Simple In-Memory Database Engine

**Task:** Week 1 – Records, Tables and Basic Commands

---

**Project Status:** Completed
