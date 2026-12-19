# Task 4: Mini Database Management System (C++)

**Project Name:** MiniDB – A Simple Multi-Table Database Engine  
**Internship:** SkillMe C++ Internship  
**Task:** Task 4 – Multi-Table Database Management System  
**Author:** Ravi Shankar Lahiri  
**Language:** C++

---

## 1. Project Overview

MiniDB is a simple command-line Database Management System developed using C++.

The main objective of this project is to extend a basic in-memory database into a more functional database engine that supports multiple tables, data manipulation, indexing, data persistence, and table joining.

The system allows users to create multiple tables, insert records, retrieve specific data, update existing records, delete records, and combine matching records from two different tables using a JOIN-like operation.

It also includes a basic indexing mechanism to improve searching performance, a benchmarking feature to compare search operations, and automated tests to verify the functionality of the database.

## 2. Features

### A. Multiple Table Management
- Create multiple tables independently.
- Switch between tables using the USE TABLE command.
- Maintain separate records for each table.
- Prevent data from different tables from mixing.

### B. CRUD Operations

The database supports the four fundamental database operations:

**1. Create / Insert**
- Insert new records into the currently selected table.
- Store records using key-value pairs.

Example:
```text
INSERT id=1 name=Ravi age=21
```

**2. Read / Select**
- Display all records from the selected table.
- Retrieve specific records using a field and its value.

Example:
```text
SELECT ALL
SELECT WHERE id 1
```

**3. Update**
- Modify existing field values in matching records.

Example:
```text
UPDATE id 1 SET name Rahul
```

**4. Delete**
- Remove records matching a specified condition.

Example:
```text
DELETE id 1
```

### C. Indexing Mechanism

The system implements a simple hash-based indexing mechanism using a C++ map.

- Create an index on a selected field.
- Store field values along with their corresponding record positions.
- Use the index when searching for records through the indexed field.
- Use linear searching for other fields.
- Rebuild the index when necessary after data modifications.

Example:
```text
INDEX id
```

### D. JOIN-Like Operation

One of the additional features of MiniDB is a JOIN-like operation that combines matching records from two different tables using a common field.

The JOIN functionality works similarly to an SQL INNER JOIN.

**Example:**

Students Table:

| id | name |
|---|---|
| 1 | Ravi |
| 2 | Rahul |

Marks Table:

| id | marks |
|---|---|
| 1 | 90 |
| 3 | 80 |

JOIN Command:
```text
JOIN Students Marks ON id
```

Expected Output:

| id | name | marks |
|---|---|---|
| 1 | Ravi | 90 |

**How JOIN Works:**
1. Accepts two table names and a common field.
2. Iterates through records of both tables.
3. Compares the values of the specified common field.
4. Combines records when the values match.
5. Displays the combined records.

The implementation uses nested loops to compare records. Therefore, its basic time complexity is O(n × m), where n and m represent the number of records in the two tables.

If both tables contain fields with the same name other than the joining field, the output uses table-name prefixes to distinguish them.

### E. Data Persistence

The database supports file-based data persistence.

- Saves records from all tables into a text file named `database.txt`.
- Loads previously saved records when the application starts.
- Preserves data even after the program terminates.
- Automatically saves the database when the QUIT command is executed.

### F. Benchmarking

The system includes a benchmarking feature to compare linear searching and indexed searching.

- Creates a sample table containing 10,000 records.
- Measures linear search execution time.
- Measures index creation time separately.
- Measures indexed search execution time.

Command:
```text
BENCHMARK
```

The results are displayed in microseconds.

### G. Automated Testing

The project includes an automated testing mode to verify important database operations.

The seven test cases cover:

1. Record insertion.
2. Record selection.
3. Record updating.
4. Record deletion.
5. Indexed searching.
6. Multiple table isolation.
7. JOIN functionality between two tables.

Run the tests using:

```text
./Task4 --test
```

Expected output:
```text
Tests passed: 7/7
```

## 3. Technologies and Concepts Used

| Technology / Concept | Purpose |
|---|---|
| C++ | Core programming language |
| STL Map | Stores records and indexing information |
| STL Vector | Stores multiple records |
| STL Set | Maintains unique column names during display |
| File Handling | Saves and loads database records |
| Stringstream | Processes user commands |
| OOP | Organizes database functionality using classes |
| Hash-based Indexing | Improves searching on indexed fields |
| Nested Loops | Implements JOIN-like functionality |
| Chrono Library | Measures execution time |

## 4. Project Structure

```text
Task4/
│
├── Task4.cpp
├── database.txt
└── README.md
```

**File Description:**

- `Task4.cpp` – Contains the complete database implementation.
- `database.txt` – Stores database records for persistence.
- `README.md` – Contains project documentation and instructions.

The database file is generated automatically when the application saves its data.

## 5. Installation and Execution

### Prerequisites

- C++ compiler (G++ recommended).
- C++11 or later.
- VS Code or any C++ development environment.

### Step 1: Compile the Program

```bash
g++ Task4.cpp -o Task4
```

### Step 2: Run the Application

On Linux / Git Bash:

```bash
./Task4
```

On Windows PowerShell:

```powershell
.\Task4.exe
```

### Step 3: Run Automated Tests

```bash
./Task4 --test
```

On Windows PowerShell:

```powershell
.\Task4.exe --test
```

## 6. Available Commands

| Command | Description |
|---|---|
| `CREATE TABLE name` | Creates a new table |
| `USE TABLE name` | Selects an existing table |
| `INSERT key=value` | Inserts a new record |
| `SELECT ALL` | Displays all records |
| `SELECT WHERE key value` | Searches for matching records |
| `UPDATE key value SET newKey newValue` | Updates matching records |
| `DELETE key value` | Deletes matching records |
| `INDEX field` | Creates an index on a field |
| `JOIN table1 table2 ON field` | Combines matching records from two tables |
| `BENCHMARK` | Compares searching performance |
| `HELP` | Displays available commands |
| `QUIT` | Saves the database and exits |

## 7. Sample Execution

```text
DB> CREATE TABLE Students
Table created: Students

DB> USE TABLE Students
Using table: Students

DB> INSERT id=1 name=Ravi
Record inserted.

DB> INSERT id=2 name=Rahul
Record inserted.

DB> CREATE TABLE Marks
Table created: Marks

DB> USE TABLE Marks
Using table: Marks

DB> INSERT id=1 marks=90
Record inserted.

DB> INSERT id=2 marks=85
Record inserted.

DB> JOIN Students Marks ON id

JOIN result:
id    name    marks
1     Ravi    90
2     Rahul   85

DB> QUIT
Database saved successfully.
Goodbye!
```

## 8. Limitations

This project is a simplified database engine intended for learning and demonstrating fundamental database concepts.

Current limitations include:

- No full SQL query parser.
- No support for complex SQL queries or nested JOIN operations.
- JOIN uses nested loops rather than an optimized database join algorithm.
- The indexing mechanism is maintained in memory and is not stored permanently.
- Records are stored in a simple text-file format.
- Values containing spaces are not supported by the current command parser.
- No user authentication or transaction management.

## 9. Learning Outcomes

Through this project, I gained practical experience in:

- Designing a basic database engine using C++.
- Implementing CRUD operations.
- Managing multiple independent tables.
- Understanding indexing and searching techniques.
- Implementing a JOIN-like operation between tables.
- Working with file handling and data persistence.
- Comparing algorithm performance through benchmarking.
- Writing automated test cases.
- Applying object-oriented programming and STL concepts.

## 10. Conclusion

MiniDB demonstrates the implementation of fundamental database management concepts using C++ without depending on an external database management system.

By incorporating multiple tables, CRUD operations, indexing, file persistence, benchmarking, automated testing, and a JOIN-like operation, the project provides a practical understanding of how basic database systems manage and retrieve information.

The project also provides a foundation for exploring more advanced database concepts and improving the efficiency and functionality of database management systems.

---

**Developed by:** Ravi Shankar Lahiri  
**Internship Organization:** SkillMe  
**Project:** Task 4 – Mini Database Management System