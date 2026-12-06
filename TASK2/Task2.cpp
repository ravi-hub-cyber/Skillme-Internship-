#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <set>

using namespace std;

using Record = map<string, string>;
using Table = vector<Record>;

const string FILE_NAME = "datavault.txt";

// Split a string into whitespace-separated tokens
vector<string> splitTokens(const string& line) {
    vector<string> tokens;
    string token;
    stringstream ss(line);

    while (ss >> token) {
        tokens.push_back(token);
    }

    return tokens;
}

// Parse a key=value expression
bool parsePair(const string& token, string& key, string& value) {
    size_t pos = token.find('=');

    if (pos == string::npos || pos == 0 || pos == token.length() - 1) {
        return false;
    }

    key = token.substr(0, pos);
    value = token.substr(pos + 1);

    return true;
}

// Parse multiple key=value assignments
bool parseAssignments(
    const vector<string>& tokens,
    int start,
    int end,
    Record& fields
) {
    fields.clear();

    if (start >= end) {
        return false;
    }

    for (int i = start; i < end; i++) {
        string key, value;

        if (!parsePair(tokens[i], key, value)) {
            return false;
        }

        if (fields.count(key)) {
            return false;
        }

        fields[key] = value;
    }

    return true;
}

// Parse WHERE conditions, including optional AND
bool parseConditions(
    const vector<string>& tokens,
    int start,
    int end,
    Record& conditions
) {
    conditions.clear();

    if (start >= end) {
        return false;
    }

    int i = start;

    while (i < end) {
        string key, value;

        if (!parsePair(tokens[i], key, value)) {
            return false;
        }

        if (conditions.count(key)) {
            return false;
        }

        conditions[key] = value;
        i++;

        if (i < end) {
            if (tokens[i] != "AND") {
                return false;
            }
            i++;
        }
    }

    return true;
}

// Check whether a record matches all conditions
bool matches(const Record& record, const Record& conditions) {
    for (const auto& condition : conditions) {
        auto it = record.find(condition.first);

        if (it == record.end() || it->second != condition.second) {
            return false;
        }
    }

    return true;
}

// Display records in a readable table
void displayRecords(const Table& records) {
    if (records.empty()) {
        cout << "No matching records found.\n";
        return;
    }

    set<string> columns;

    for (const auto& record : records) {
        for (const auto& field : record) {
            columns.insert(field.first);
        }
    }

    vector<string> headers(columns.begin(), columns.end());
    vector<int> widths;

    for (const string& header : headers) {
        int width = header.length();

        for (const auto& record : records) {
            auto it = record.find(header);

            if (it != record.end()) {
                width = max(width, (int)it->second.length());
            }
        }

        widths.push_back(width + 2);
    }

    for (int i = 0; i < (int)headers.size(); i++) {
        cout << left << setw(widths[i]) << headers[i];
    }

    cout << '\n';

    for (int width : widths) {
        cout << string(width - 1, '-') << " ";
    }

    cout << '\n';

    for (const auto& record : records) {
        for (int i = 0; i < (int)headers.size(); i++) {
            auto it = record.find(headers[i]);

            string value = (it != record.end())
                               ? it->second
                               : "-";

            cout << left << setw(widths[i]) << value;
        }

        cout << '\n';
    }

    cout << "\nTotal records: " << records.size() << '\n';
}

// Save all records to a text file
void saveTable(const Table& table) {
    ofstream file(FILE_NAME);

    if (!file.is_open()) {
        cout << "Error: Could not save database.\n";
        return;
    }

    for (const auto& record : table) {
        bool first = true;

        for (const auto& field : record) {
            if (!first) {
                file << ";";
            }

            file << field.first << "=" << field.second;
            first = false;
        }

        file << '\n';
    }

    file.close();

    cout << "Database saved successfully.\n";
}

// Load records from a text file
void loadTable(Table& table) {
    ifstream file(FILE_NAME);

    if (!file.is_open()) {
        cout << "No previous database found. Starting fresh.\n";
        return;
    }

    table.clear();

    string line;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        Record record;
        stringstream ss(line);
        string field;
        bool valid = true;

        while (getline(ss, field, ';')) {
            string key, value;

            if (!parsePair(field, key, value) ||
                record.count(key)) {
                valid = false;
                break;
            }

            record[key] = value;
        }

        if (valid && !record.empty()) {
            table.push_back(record);
        }
    }

    file.close();

    cout << table.size() << " record(s) loaded successfully.\n";
}

// Display all available commands
void showHelp() {
    cout << "\n========== DATAVAULT COMMANDS ==========\n";

    cout << "INSERT name=Ravi age=21\n";
    cout << "SELECT ALL\n";
    cout << "SELECT WHERE age=21\n";
    cout << "SELECT WHERE age=21 AND name=Ravi\n";
    cout << "UPDATE WHERE name=Ravi SET age=22\n";
    cout << "DELETE WHERE name=Ravi\n";
    cout << "HELP\n";
    cout << "QUIT\n";

    cout << "========================================\n";
}

// Insert a new record
void insertRecord(const vector<string>& tokens, Table& table) {
    Record record;

    if (!parseAssignments(tokens, 1, tokens.size(), record)) {
        cout << "Error: Invalid or duplicate key=value pair.\n";
        return;
    }

    table.push_back(record);

    cout << "Record inserted successfully.\n";
}

// SELECT WHERE implementation
void selectWhere(
    const vector<string>& tokens,
    Table& table
) {
    Record conditions;

    if (!parseConditions(tokens, 2, tokens.size(), conditions)) {
        cout << "Error: Invalid WHERE condition.\n";
        return;
    }

    Table result;

    for (const auto& record : table) {
        if (matches(record, conditions)) {
            result.push_back(record);
        }
    }

    displayRecords(result);
}

// UPDATE WHERE ... SET implementation
void updateWhere(
    const vector<string>& tokens,
    Table& table
) {
    int setPosition = -1;

    for (int i = 2; i < (int)tokens.size(); i++) {
        if (tokens[i] == "SET") {
            setPosition = i;
            break;
        }
    }

    if (setPosition == -1) {
        cout << "Error: SET keyword is missing.\n";
        return;
    }

    Record conditions;
    Record updates;

    if (!parseConditions(tokens, 2, setPosition, conditions)) {
        cout << "Error: Invalid WHERE condition.\n";
        return;
    }

    if (!parseAssignments(
            tokens, setPosition + 1, tokens.size(), updates)) {
        cout << "Error: Invalid SET fields.\n";
        return;
    }

    int count = 0;

    for (auto& record : table) {
        if (matches(record, conditions)) {
            for (const auto& field : updates) {
                record[field.first] = field.second;
            }

            count++;
        }
    }

    cout << count << " record(s) updated successfully.\n";
}

// DELETE WHERE implementation
void deleteWhere(
    const vector<string>& tokens,
    Table& table
) {
    Record conditions;

    if (!parseConditions(tokens, 2, tokens.size(), conditions)) {
        cout << "Error: Invalid WHERE condition.\n";
        return;
    }

    Table remainingRecords;
    int deleted = 0;

    for (const auto& record : table) {
        if (matches(record, conditions)) {
            deleted++;
        } else {
            remainingRecords.push_back(record);
        }
    }

    table = remainingRecords;

    cout << deleted << " record(s) deleted successfully.\n";
}

// Main command processor
void processCommand(const vector<string>& tokens, Table& table) {
    if (tokens.empty()) {
        return;
    }

    const string& command = tokens[0];

    if (command == "INSERT") {
        insertRecord(tokens, table);
    }

    else if (command == "SELECT") {
        if (tokens.size() == 2 && tokens[1] == "ALL") {
            displayRecords(table);
        }
        else if (tokens.size() >= 3 && tokens[1] == "WHERE") {
            selectWhere(tokens, table);
        }
        else {
            cout << "Error: Invalid SELECT command.\n";
        }
    }

    else if (command == "UPDATE") {
        if (tokens.size() >= 5 && tokens[1] == "WHERE") {
            updateWhere(tokens, table);
        }
        else {
            cout << "Error: Invalid UPDATE command.\n";
        }
    }

    else if (command == "DELETE") {
        if (tokens.size() >= 3 && tokens[1] == "WHERE") {
            deleteWhere(tokens, table);
        }
        else {
            cout << "Error: Invalid DELETE command.\n";
        }
    }

    else if (command == "HELP") {
        if (tokens.size() == 1) {
            showHelp();
        } else {
            cout << "Error: HELP takes no arguments.\n";
        }
    }

    else {
        cout << "Error: Unknown command. Type HELP for commands.\n";
    }
}

// Main function
int main() {
    Table table;

    cout << "====================================\n";
    cout << "   DATAVAULT - MINI DATABASE ENGINE\n";
    cout << "====================================\n";

    // Load previous data
    loadTable(table);

    cout << "\nType HELP to see available commands.\n";

    string input;

    while (true) {
        cout << "\nDataVault> ";

        if (!getline(cin, input)) {
            saveTable(table);
            break;
        }

        vector<string> tokens = splitTokens(input);

        if (tokens.empty()) {
            continue;
        }

        if (tokens[0] == "QUIT") {
            if (tokens.size() != 1) {
                cout << "Error: QUIT takes no arguments.\n";
                continue;
            }

            saveTable(table);
            cout << "Exiting DataVault. Goodbye!\n";
            break;
        }

        processCommand(tokens, table);
    }

    return 0;
}
