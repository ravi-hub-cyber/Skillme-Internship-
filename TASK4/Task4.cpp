#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <chrono>
#include <iomanip>

using namespace std;

using Record = map<string, string>;

// Splits a string using a delimiter
vector<string> split(string s, char delimiter)
{
    vector<string> result;
    string item;
    stringstream ss(s);

    while (getline(ss, item, delimiter))
        result.push_back(item);

    return result;
}

// Converts key=value into a pair
bool parsePair(string s, string &key, string &value)
{
    size_t pos = s.find('=');

    if (pos == string::npos)
        return false;

    key = s.substr(0, pos);
    value = s.substr(pos + 1);

    return !key.empty();
}

// Table class
class Table
{
private:
    vector<Record> records;

    // Index for faster searching
    map<string, set<int>> index;

    string indexField = "id";

public:

    // Build index
    void buildIndex()
    {
        index.clear();

        for (int i = 0; i < records.size(); i++)
        {
            if (records[i].count(indexField))
                index[records[i][indexField]].insert(i);
        }
    }

    // Insert record
    void insert(Record record)
    {
        records.push_back(record);
        buildIndex();
    }

    // Display all records
    void selectAll()
    {
        if (records.empty())
        {
            cout << "No records found." << endl;
            return;
        }

        for (auto &record : records)
        {
            for (auto &field : record)
                cout << field.first << "=" << field.second << " ";

            cout << endl;
        }
    }

    // Search records
    void selectWhere(string key, string value)
    {
        if (key == indexField && index.count(value))
        {
            for (int i : index[value])
            {
                for (auto &field : records[i])
                    cout << field.first << "=" << field.second << " ";

                cout << endl;
            }

            return;
        }

        for (auto &record : records)
        {
            if (record.count(key) && record.at(key) == value)
            {
                for (auto &field : record)
                    cout << field.first << "=" << field.second << " ";

                cout << endl;
            }
        }
    }

    // Update matching records
    void updateWhere(string key, string value,
                     string newKey, string newValue)
    {
        int updated = 0;

        for (auto &record : records)
        {
            if (record.count(key) && record[key] == value)
            {
                record[newKey] = newValue;
                updated++;
            }
        }

        if (newKey == indexField)
            buildIndex();

        cout << updated << " record(s) updated." << endl;
    }

    // Delete matching records
    void deleteWhere(string key, string value)
    {
        vector<Record> remaining;

        for (auto record : records)
        {
            if (!(record.count(key) && record[key] == value))
                remaining.push_back(record);
        }

        int deleted = records.size() - remaining.size();

        records = remaining;

        buildIndex();

        cout << deleted << " record(s) deleted." << endl;
    }

    // Return records for JOIN
    vector<Record> getRecords()
    {
        return records;
    }

    // Load records
    void loadRecords(vector<Record> data)
    {
        records = data;
        buildIndex();
    }

    // Benchmark searching
    void benchmark(string key, string value)
    {
        auto start = chrono::high_resolution_clock::now();

        int count = 0;

        for (auto &record : records)
        {
            if (record.count(key) && record.at(key) == value)
                count++;
        }

        auto end = chrono::high_resolution_clock::now();

        auto duration =
            chrono::duration_cast<chrono::microseconds>(
                end - start).count();

        cout << "Matching records: " << count << endl;
        cout << "Search time: " << duration
             << " microseconds" << endl;
    }
};


// Simple Database Management System
class DataVault
{
private:

    map<string, Table> tables;

    string currentTable;

    const string filename = "database.txt";

public:

    // Create table
    void createTable(string name)
    {
        if (tables.count(name))
        {
            cout << "Table already exists." << endl;
            return;
        }

        tables[name] = Table();

        cout << "Table created: " << name << endl;
    }

    // Select table
    void useTable(string name)
    {
        if (!tables.count(name))
        {
            cout << "Table does not exist." << endl;
            return;
        }

        currentTable = name;

        cout << "Using table: " << name << endl;
    }

    // Insert record
    void insertRecord(string data)
    {
        if (currentTable.empty())
        {
            cout << "Please select a table first." << endl;
            return;
        }

        Record record;

        vector<string> fields = split(data, ' ');

        for (string field : fields)
        {
            string key, value;

            if (parsePair(field, key, value))
                record[key] = value;
        }

        if (record.empty() || !record.count("id"))
        {
            cout << "Invalid record. ID is required." << endl;
            return;
        }

        tables[currentTable].insert(record);

        cout << "Record inserted." << endl;
    }

    // Select all records
    void selectAll()
    {
        if (currentTable.empty())
        {
            cout << "No table selected." << endl;
            return;
        }

        tables[currentTable].selectAll();
    }

    // JOIN function
    void joinTables(string table1, string table2, string field)
    {
        if (!tables.count(table1) || !tables.count(table2))
        {
            cout << "Table not found." << endl;
            return;
        }

        vector<Record> records1 =
            tables[table1].getRecords();

        vector<Record> records2 =
            tables[table2].getRecords();

        cout << "\nJOIN result:\n";

        cout << left
             << setw(6) << field
             << setw(12) << "name"
             << setw(12) << "marks"
             << endl;

        for (auto &r1 : records1)
        {
            for (auto &r2 : records2)
            {
                if (r1.count(field) &&
                    r2.count(field) &&
                    r1.at(field) == r2.at(field))
                {
                    cout << left
                         << setw(6) << r1.at(field);

                    cout << setw(12)
                         << (r1.count("name") ?
                             r1.at("name") : "-");

                    cout << setw(12)
                         << (r2.count("marks") ?
                             r2.at("marks") : "-");

                    cout << endl;
                }
            }
        }
    }

    // Save database
    void saveDatabase()
    {
        ofstream file(filename);

        if (!file)
        {
            cout << "Error saving database." << endl;
            return;
        }

        for (auto &table : tables)
        {
            file << "TABLE " << table.first << endl;

            vector<Record> data =
                table.second.getRecords();

            for (auto &record : data)
            {
                bool first = true;

                for (auto &field : record)
                {
                    if (!first)
                        file << ";";

                    file << field.first << "="
                         << field.second;

                    first = false;
                }

                file << endl;
            }

            file << "END" << endl;
        }

        file.close();

        cout << "Database saved successfully." << endl;
    }

    // Load database
    void loadDatabase()
    {
        ifstream file(filename);

        if (!file)
            return;

        string line;
        string tableName;

        while (getline(file, line))
        {
            if (line.substr(0, 6) == "TABLE ")
            {
                tableName = line.substr(6);
                tables[tableName] = Table();
            }

            else if (line == "END")
            {
                tableName = "";
            }

            else if (!tableName.empty() && !line.empty())
            {
                Record record;

                vector<string> fields = split(line, ';');

                for (string field : fields)
                {
                    string key, value;

                    if (parsePair(field, key, value))
                        record[key] = value;
                }

                if (!record.empty())
                    tables[tableName].insert(record);
            }
        }

        file.close();
    }

    // HELP section
    void help()
    {
        cout << "\n========== HELP ==========\n";

        cout << "CREATE TABLE tableName\n";
        cout << "USE TABLE tableName\n";
        cout << "INSERT id=1 name=Ravi\n";
        cout << "SELECT ALL\n";
        cout << "UPDATE WHERE id=1 SET name=Rahul\n";
        cout << "DELETE WHERE id=1\n";
        cout << "JOIN Students Marks ON id\n";
        cout << "BENCHMARK id=1\n";
        cout << "HELP\n";
        cout << "QUIT\n";

        cout << "==========================\n";
    }

    // Command execution
    void run()
    {
        loadDatabase();

        cout << "Simple Database Management System" << endl;
        cout<<"Type HELP to see commands."<<endl;

        string command;

        while (true)
        {
            cout << "\nDB> ";

            getline(cin, command);

            stringstream ss(command);

            string operation;

            ss >> operation;

            if (operation == "CREATE")
            {
                string keyword, name;

                ss >> keyword >> name;

                if (keyword == "TABLE" && !name.empty())
                    createTable(name);
                else
                    cout << "Invalid command." << endl;
            }

            else if (operation == "USE")
            {
                string keyword, name;

                ss >> keyword >> name;

                if (keyword == "TABLE" && !name.empty())
                    useTable(name);
                else
                    cout << "Invalid command." << endl;
            }

            else if (operation == "INSERT")
            {
                string data;

                getline(ss, data);

                insertRecord(data);
            }

            else if (operation == "SELECT")
            {
                string option;

                ss >> option;

                if (option == "ALL")
                    selectAll();
                else
                    cout << "Invalid SELECT command." << endl;
            }

            else if (operation == "JOIN")
            {
                string table1, table2, keyword, field;

                ss >> table1 >> table2 >> keyword >> field;

                if (keyword == "ON" &&
                    !table1.empty() &&
                    !table2.empty() &&
                    !field.empty())
                {
                    joinTables(table1, table2, field);
                }
                else
                    cout << "Invalid JOIN command." << endl;
            }

            else if (operation == "UPDATE")
            {
                string keyword, condition, setKeyword, newField;

                ss >> keyword >> condition
                   >> setKeyword >> newField;

                string key, value, newKey, newValue;

                if (keyword == "WHERE" &&
                    setKeyword == "SET" &&
                    parsePair(condition, key, value) &&
                    parsePair(newField, newKey, newValue) &&
                    !currentTable.empty())
                {
                    tables[currentTable].updateWhere(
                        key, value, newKey, newValue);
                }
                else
                    cout << "Invalid UPDATE command." << endl;
            }

            else if (operation == "DELETE")
            {
                string keyword, condition;

                ss >> keyword >> condition;

                string key, value;

                if (keyword == "WHERE" &&
                    parsePair(condition, key, value) &&
                    !currentTable.empty())
                {
                    tables[currentTable].deleteWhere(key, value);
                }
                else
                    cout << "Invalid DELETE command." << endl;
            }

            else if (operation == "BENCHMARK")
            {
                string condition, key, value;

                ss >> condition;

                if (parsePair(condition, key, value) &&
                    !currentTable.empty())
                {
                    tables[currentTable].benchmark(key, value);
                }
                else
                    cout << "Invalid BENCHMARK command." << endl;
            }

            else if (operation == "HELP")
            {
                help();
            }

            else if (operation == "QUIT")
            {
                saveDatabase();

                cout << "Goodbye!" << endl;

                break;
            }

            else
            {
                cout << "Unknown command. Type HELP." << endl;
            }
        }
    }
};


// Main function
int main()
{
    DataVault db;

    db.run();

    return 0;
}
