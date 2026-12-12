# DataVault: A Simple In-Memory Database Engine

A small command-line database engine written in **C++17**. DataVault stores records as key-value maps, supports basic CRUD operations, saves data to a text file, and uses a hash-based index to speed up lookups on a selected field.

This version combines the work from the first three weeks of the SkillMe task guide:

- **Week 1:** Records, tables and basic commands.
- **Week 2:** Filtering, updating, deleting and file persistence.
- **Week 3:** Hash-based indexing and lookup benchmarking.

## 1. Project Objectives

The project demonstrates how a basic database engine can:

1. Store flexible records containing key-value pairs.
2. Parse and execute commands entered through a command-line interface.
3. Filter, update and delete records using a condition.
4. Save records to disk and load them when the program starts.
5. Build a hash-based index for a selected field.
6. Keep the index synchronized when records change.
7. Compare indexed lookup with a linear scan using `std::chrono`.

## 2. Technologies and C++ Concepts

| Technology / Concept | Purpose |
|---|---|
| C++17 | Main programming language |
| `std::vector` | Stores all records in the table |
| `std::map` | Stores fields of an individual record |
| `std::unordered_map` | Maps indexed field values to record positions |
| File handling (`fstream`) | Saves and loads records |
| `std::chrono` | Measures lookup execution time |
| Command parsing | Reads and validates user commands |

### Main Data Structures

Each record is represented by:

```cpp
using Record = map<string, string>;
```

The complete table is:

```cpp
using Table = vector<Record>;
```

The hash-based index is:

```cpp
unordered_map<string, vector<size_t>> index;
```

For example, when `name` is indexed, the index may conceptually contain:

```text
"Asha"  -> [0, 3]
"Ravi"  -> [1]
"Rahul" -> [2]
```

The numbers represent positions of records in the vector.

## 3. Project Structure

```text
DataVault/
|
|-- Task3.cpp
|-- README.md
|-- datavault.db
```

- `Task3.cpp` contains the complete program.
- `README.md` contains project documentation.
- `datavault.db` is created automatically when data is saved.

## 4. Requirements

- A C++ compiler supporting C++17.
- Windows, Linux or macOS.
- A terminal or an IDE such as Visual Studio Code.

Check your compiler:

```bash
g++ --version
```

## 5. Compilation and Execution

### Windows (MinGW / VS Code Terminal)

Compile:

```bash
g++ -std=c++17 -O2 -Wall -Wextra Task3.cpp -o Task3.exe
```

Run:

```bash
.\Task3.exe
```

### Linux / macOS

Compile:

```bash
g++ -std=c++17 -O2 -Wall -Wextra Task3.cpp -o DataVault
```

Run:

```bash
./DataVault
```

The program checks for `datavault.db` at startup. If the file exists, saved records are loaded. Otherwise, it starts with an empty table.

## 6. Command Reference

Commands are written in uppercase. Field names and values are case-sensitive.

### 6.1 INSERT

Insert a new record with key-value pairs.

```text
INSERT name=Asha age=21
```

Expected message:

```text
Record inserted successfully.
```

### 6.2 SELECT ALL

Display every record in the table.

```text
SELECT ALL
```

### 6.3 SELECT WHERE

Display only records matching a field-value condition.

```text
SELECT WHERE name=Asha
```

If the selected field is the currently indexed field, DataVault uses the hash index. Otherwise, it performs a linear scan.

### 6.4 UPDATE WHERE ... SET

Update one or more fields in every record matching the condition.

```text
UPDATE WHERE name=Asha SET age=22
```

If an update changes the indexed field, the old index entry is removed and the new entry is added.

### 6.5 DELETE WHERE

Delete all records matching a condition.

```text
DELETE WHERE name=Asha
```

After deletion, DataVault rebuilds the index because removing records from a vector changes the positions of later records.

### 6.6 INDEX

Build a hash-based index on a field:

```text
INDEX name
```

You can change the indexed field at runtime:

```text
INDEX age
```

Only one field is indexed at a time in this implementation. Building a new index replaces the previous one.

### 6.7 BENCHMARK

Run a performance comparison using a generated dataset of 10,000 records:

```text
BENCHMARK
```

Choose a custom dataset size:

```text
BENCHMARK 50000
```

The benchmark:

1. Generates records with unique names.
2. Builds a hash index on the `name` field.
3. Repeats the same lookup using a linear scan.
4. Repeats the lookup using the hash index.
5. Prints the measured times and an observed speed ratio.

The benchmark uses a separate temporary dataset. It does not insert benchmark records into your saved database.

### 6.8 HELP

Display the supported commands:

```text
HELP
```

### 6.9 QUIT

Save the current records to `datavault.db` and exit:

```text
QUIT
```

Data is also saved if the program receives an end-of-input signal through the terminal.

## 7. How the Hash Index Works

Suppose the table contains:

| Position | Name | Age |
|---:|---|---:|
| 0 | Asha | 21 |
| 1 | Ravi | 20 |
| 2 | Rahul | 22 |
| 3 | Asha | 23 |

After running:

```text
INDEX name
```

The index conceptually becomes:

```text
Asha  -> [0, 3]
Ravi  -> [1]
Rahul -> [2]
```

Now execute:

```text
SELECT WHERE name=Asha
```

Instead of checking every record, DataVault searches the hash index for `Asha` and obtains the matching record positions.

### Linear Search vs Indexed Search

**Linear Search**

- Checks records one by one.
- Worst-case time complexity is O(n).
- Does not require an additional index structure.

**Hash-Based Lookup**

- Uses `std::unordered_map` to find the corresponding bucket.
- Average hash-table lookup complexity is O(1).
- Returns the positions of matching records.
- Requires additional memory for the index.

The O(1) complexity describes the average hash-table lookup, not the total cost of printing or processing every matching record. In the worst case, hash collisions can make lookup slower.

## 8. How the Index Stays Synchronized

An index is useful only if it always reflects the current table.

DataVault handles the main operations as follows:

| Operation | Index Maintenance |
|---|---|
| INSERT | Adds the new record's position to the matching index bucket |
| UPDATE | Removes the old indexed value and adds the updated value |
| DELETE | Rebuilds the index because vector positions may shift |
| Startup / LOAD | Rebuilds the index after loading records |
| INDEX | Builds an index for the selected field |

This prevents the index from pointing to outdated record positions or values.

## 9. Data Persistence and File Format

DataVault stores records in a plain-text file named:

```text
datavault.db
```

Each line represents one record. Fields within a record are separated by semicolons, and each field uses `key=value` format.

Example:

```text
age=21;name=Asha
age=20;name=Ravi
age=22;name=Rahul
```

The fields are written in map key order.

### Persistence Workflow

1. At startup, the program checks whether `datavault.db` exists.
2. If it exists, the program loads valid records.
3. The user performs database operations in memory.
4. When the user enters `QUIT`, the program saves the records.
5. On the next run, the saved records are loaded again.

**Format limitation:** This simple text format does not support spaces, semicolons or equals signs inside values. Values must be single tokens. Field names may contain letters, digits and underscores.

## 10. Example Demonstration

Start the program and enter:

```text
INSERT name=Asha age=21
INSERT name=Ravi age=20
INSERT name=Rahul age=22
INSERT name=Asha age=23

SELECT ALL

INDEX name

SELECT WHERE name=Asha

UPDATE WHERE name=Ravi SET age=21

SELECT WHERE name=Ravi

DELETE WHERE name=Rahul

SELECT ALL

BENCHMARK 10000

QUIT
```

This demonstration proves:

- Records can be inserted and displayed.
- A hash index can be created on the `name` field.
- An indexed query can return multiple matching records.
- Updating and deleting records work.
- The benchmark compares two lookup methods.
- The database is saved before exit.

Run the executable again and enter `SELECT ALL` to verify that the records persist.

## 11. Sample Output

The following is a representative run using the commands shown. The exact benchmark timings and speed ratio will vary depending on your computer, compiler, optimization settings and system load.

```text
No previous data file found. Starting with an empty table.

Welcome to DataVault - A Simple In-Memory Database Engine
Type HELP to see available commands.

DataVault> INSERT name=Aniket age=21
Record inserted successfully.

DataVault> INSERT name=Ravi age=20
Record inserted successfully.

DataVault> INSERT name=Rahul age=22
Record inserted successfully.

DataVault> INSERT name=Aniket age=23
Record inserted successfully.

DataVault> SELECT ALL
age   name
------------
21    Aniket
20    Ravi
22    Rahul
23    Aniket
4 record(s) displayed.

DataVault> INDEX name
Hash index created on field 'name'.
4 record(s) included in the index.
Records without this field are not included.

DataVault> SELECT WHERE name=Aniket
[Index used on field: name]
age   name
------------
21    Aniket
23    Aniket
2 record(s) displayed.

DataVault> UPDATE WHERE name=Ravi SET age=21
1 record(s) updated successfully.

DataVault> DELETE WHERE name=Rahul
1 record(s) deleted.

DataVault> SELECT ALL
age   name
------------
21    Aniket
21    Ravi
23    Aniket
3 record(s) displayed.

DataVault> BENCHMARK 10000

========== LOOKUP BENCHMARK ==========
Records: 10000
Search target: User9999
Queries per method: 200
Linear scan time: [varies] microseconds
Indexed lookup time: [varies] microseconds
Linear matches counted: 200
Indexed matches counted: 200
Observed speed ratio: [varies]x
Note: Results depend on hardware, compiler and system load.
Index construction time is not included in query timings.
======================================

DataVault> QUIT
Database saved to datavault.db.
Goodbye!
```

When you run the program again after quitting, it should load the three saved records:

```text
3 record(s) loaded from datavault.db.

Welcome to DataVault - A Simple In-Memory Database Engine
Type HELP to see available commands.

DataVault> SELECT ALL
```

The table will contain the two Aniket records and the updated Ravi record.

## 12. Complexity Overview

Let `n` be the number of records and `k` be the number of matching records.

| Operation | Approximate Complexity |
|---|---|
| INSERT | O(log m) for map insertion, plus average O(1) index bucket access |
| SELECT ALL | O(n), excluding formatting costs |
| SELECT WHERE without index | O(n) |
| SELECT WHERE with index | Average O(1 + k) |
| UPDATE WHERE without index | O(n) plus update work |
| DELETE WHERE | O(n) plus O(n) index rebuilding when an index is active |
| Build INDEX | O(n) average, excluding hash collision effects |

Here, `m` is the number of fields in a record. Actual performance depends on the data and implementation.

## 13. Testing Checklist

Before pushing the project to GitHub, verify:

- [ ] INSERT accepts valid key-value pairs.
- [ ] SELECT ALL displays inserted records.
- [ ] Invalid commands display friendly error messages.
- [ ] SELECT WHERE returns the correct matching records.
- [ ] UPDATE WHERE changes only matching records.
- [ ] DELETE WHERE removes only matching records.
- [ ] INDEX creates an index on the selected field.
- [ ] Indexed SELECT returns the same results as a linear scan.
- [ ] The index remains correct after INSERT, UPDATE and DELETE.
- [ ] INDEX can be switched to another field.
- [ ] BENCHMARK runs with at least 1,000 records.
- [ ] QUIT saves the database.
- [ ] Restarting the program restores saved records.

## 14. Limitations and Possible Future Improvements

This is an educational mini database, not a production database system.

Possible future improvements include:

- Supporting multiple indexes simultaneously.
- Supporting values containing spaces.
- Adding multiple conditions with AND.
- Adding sorting and range queries.
- Improving the file format with escaping or a structured serialization format.
- Adding automated unit tests.
- Supporting multiple named tables.

## 15. Learning Outcomes

By completing this project, you practise:

- C++ STL containers: `vector`, `map` and `unordered_map`.
- Command parsing and input validation.
- CRUD operations.
- File handling and persistence.
- Hash-based indexing.
- Maintaining data structure consistency.
- Performance measurement using `std::chrono`.
- Comparing linear search with hash-based lookup.

## 16. Author

**Ravi Shankar Lahiri**

B.Tech – Computer Science and Engineering  
Haldia Institute of Technology

**Project:** DataVault – A Simple In-Memory Database Engine  
**Language:** C++17  
**Program Type:** Command-Line Application  
**Internship Track:** C++ / DSA  
**Internship Task:** Week 3 – Indexing for Fast Lookup