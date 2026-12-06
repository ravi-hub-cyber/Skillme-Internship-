# DataVault – A Simple In-Memory Database Engine

## 📌 Project Overview

DataVault is a simple command-line database management system developed using **C++** as part of Task 2 of the SkillMe Internship Program.

This project extends the basic database engine developed in Task 1 by introducing conditional data operations and file persistence. It allows users to insert, retrieve, update, and delete records using simple SQL-like commands.

The application stores records in memory and supports saving and loading data from a file so that records remain available even after the program is closed.

## 🚀 Features

- **INSERT:** Add new records to the database.
- **SELECT ALL:** Display all stored records.
- **SELECT WHERE:** Retrieve records based on specific conditions.
- **UPDATE WHERE:** Modify existing records that match a condition.
- **DELETE WHERE:** Remove records that match a condition.
- **File Persistence:** Save database records to a file.
- **Automatic Loading:** Load previously saved records when the program starts.
- **Automatic Saving:** Save database records when the user exits.
- **Input Validation:** Handle invalid commands and inputs.

## 🛠️ Technologies Used

- Programming Language: C++
- Data Structures: `vector` and `map`
- File Handling: C++ File Streams (`ifstream` and `ofstream`)
- Development Environment: Visual Studio Code
- Compiler: GCC (g++)

## 📂 Project Structure

```text
TASK2/
│
├── Task2.cpp
├── database.txt
└── README.md
```

## ⚙️ How to Compile and Run

### Step 1: Clone the Repository

```bash
git clone <your-repository-url>
```

### Step 2: Navigate to the TASK2 Directory

```bash
cd SkillMe-Internship/TASK2
```

### Step 3: Compile the Program

```bash
g++ Task2.cpp -o Task2
```

### Step 4: Run the Program

**Windows:**
```bash
Task2.exe
```

**Linux / macOS:**
```bash
./Task2
```

## 💻 Available Commands

| Command | Description |
|---|---|
| `INSERT name=Aniket age=22` | Insert a new record |
| `SELECT ALL` | Display all records |
| `SELECT WHERE name=Aniket` | Find records matching a condition |
| `UPDATE WHERE name=Aniket SET age=25` | Update matching records |
| `DELETE WHERE name=Aniket` | Delete matching records |
| `HELP` | Display available commands |
| `QUIT` | Save data and exit |

*Note: Commands are illustrative examples of the supported command format.*

## 📸 Sample Output

```text
========== DataVault Database ==========
1. INSERT
2. SELECT ALL
3. SELECT WHERE
4. UPDATE WHERE
5. DELETE WHERE
6. HELP
7. QUIT

> INSERT name=Aniket age=22

Record inserted successfully!

> SELECT ALL

Name: Aniket
Age: 22

> UPDATE WHERE name=Aniket SET age=25

Record updated successfully!

> SELECT WHERE name=Aniket

Name: Aniket
Age: 25

> DELETE WHERE name=Aniket

Record deleted successfully!

> QUIT

Database saved successfully!
Exiting DataVault...
```

*Sample output is illustrative; actual output may vary depending on the program implementation.*

## 💾 Data Persistence

DataVault uses file handling to maintain records between program executions.

- When the program starts, it attempts to load previously saved records from `database.txt`.
- Changes made during execution are stored in memory.
- When the user executes the `QUIT` command, the database is saved to the file.

This ensures that the stored data is preserved for future sessions.

## 🎯 Learning Outcomes

Through this task, I gained practical experience in:

- Implementing conditional database operations.
- Working with C++ STL containers.
- Performing CRUD operations.
- Handling file input and output.
- Implementing data persistence.
- Improving command parsing and input validation.
- Building a command-line database application.

## 👨‍💻 Internship Information

**Organization:** SkillMe  
**Program:** C++ / DSA Internship  
**Task:** Task 2 – Database Operations and File Persistence  
**Project:** DataVault – A Simple In-Memory Database Engine

---

**Developed by Ravi Shankar Lahiri**
