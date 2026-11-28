#include<iostream>
#include<sstream>
#include<map>
#include<string>
#include<vector>
#include<iomanip>
using namespace std;

void insertRecord(vector<map<string, string>>& database, const string& command) {
    istringstream input(command);
    string operation, token;

    map<string, string> record;

    input >> operation;

    while (input >> token) {
        size_t pos = token.find('=');

        if (pos == string::npos || pos == 0 || pos == token.length() - 1) {
            cout << "Error: Invalid key-value format!\n";
            return;
        }

        string key = token.substr(0, pos);
        string value = token.substr(pos + 1);

        if (record.find(key) != record.end()) {
            cout << "Error: Duplicate field!\n";
            return;
        }

        record[key] = value;
    }

    if (record.empty() || record.find("name") == record.end() ||
        record.find("age") == record.end()) {
        cout << "Error: Name and age are required!\n";
        return;
    }

    database.push_back(record);

    cout << "Record inserted successfully!\n";
}

void selectAllRecords(const vector<map<string, string>>& database) {
    if (database.empty()) {
        cout << "No records found!" << endl;
        return;
    }

    cout << "\n===== ALL RECORDS =====" << endl;

    cout << left << setw(14) << "NAME" << "AGE" << endl;
    cout << "------------------------" << endl;

    for (size_t i = 0; i < database.size(); i++) {
        cout << left << setw(14) << database[i].at("name")
             << database[i].at("age") << endl;
    }
}


void showHelp()
{
    cout << "\n========== HELP ==========\n";

    cout << "1. INSERT name=Ravi age=21  - Insert a new record\n";

    cout << "2. SELECT ALL               - Display all records\n";

    cout << "3. HELP                     - Show available commands\n";

    cout << "4. QUIT                     - Exit the database system\n";

    cout << "==========================\n";
}


int main() {
    vector<map<string, string>> database;

    string command;

    cout << "================================\n";
    cout << "       TINY DATABASE SYSTEM\n";
    cout << "================================\n";
    cout<<endl;
    cout << "Type HELP to see available commands.\n";

    while (true) {
        cout << "\nEnter Command: ";

        getline(cin, command);

        if (command.empty()) {
            cout << "Please enter a command!\n";
            continue;
        }

        if (command.find("INSERT") == 0) {
            insertRecord(database, command);
        }

        else if (command == "SELECT ALL") {
            selectAllRecords(database);
        }

        else if (command == "HELP") {
            showHelp();
        }

        else if (command == "QUIT") {
            cout << "Exiting Database System...\n";
            break;
        }

        else {
            cout << "Invalid command! Type HELP for assistance.\n";
        }
    }

    return 0;
}