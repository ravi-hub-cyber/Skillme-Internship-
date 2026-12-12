#include <algorithm>
#include <chrono>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

using Record = map<string, string>;
using Table = vector<Record>;

class DataVault {
private:
    Table records;
    string indexedField;
    unordered_map<string, vector<size_t>> index;
    const string dataFile = "datavault.db";

    static vector<string> splitWhitespace(const string& line) {
        istringstream input(line);
        vector<string> tokens;
        string token;
        while (input >> token) {
            tokens.push_back(token);
        }
        return tokens;
    }

    static bool validKey(const string& key) {
        if (key.empty()) return false;

        for (unsigned char ch : key) {
            if (!isalnum(ch) && ch != '_') return false;
        }
        return true;
    }

    static bool validValue(const string& value) {
        // This simple command/file format uses spaces and semicolons as separators.
        return !value.empty() &&
               value.find(';') == string::npos &&
               value.find('=') == string::npos &&
               value.find_first_of(" \t\r\n") == string::npos;
    }

    static bool parsePair(const string& token, string& key, string& value) {
        size_t equalPosition = token.find('=');

        if (equalPosition == string::npos || equalPosition == 0 ||
            equalPosition == token.size() - 1) {
            return false;
        }

        key = token.substr(0, equalPosition);
        value = token.substr(equalPosition + 1);

        return validKey(key) && validValue(value);
    }

    static bool parsePairs(const vector<string>& tokens, size_t start,
                           Record& fields, string& error) {
        if (start >= tokens.size()) {
            error = "Please provide at least one key=value pair.";
            return false;
        }

        for (size_t i = start; i < tokens.size(); ++i) {
            string key, value;

            if (!parsePair(tokens[i], key, value)) {
                error = "Invalid field '" + tokens[i] +
                        "'. Use the format key=value (without spaces).";
                return false;
            }

            if (fields.count(key)) {
                error = "Duplicate field '" + key + "' in the same command.";
                return false;
            }

            fields[key] = value;
        }

        return true;
    }

    void addToIndex(size_t position) {
        if (indexedField.empty() || position >= records.size()) return;

        auto field = records[position].find(indexedField);
        if (field != records[position].end()) {
            index[field->second].push_back(position);
        }
    }

    void removeFromIndex(size_t position, const string& oldValue) {
        if (indexedField.empty()) return;

        auto bucket = index.find(oldValue);
        if (bucket == index.end()) return;

        auto& positions = bucket->second;
        positions.erase(remove(positions.begin(), positions.end(), position),
                        positions.end());

        if (positions.empty()) {
            index.erase(bucket);
        }
    }

    void rebuildIndex() {
        index.clear();

        if (indexedField.empty()) return;

        for (size_t i = 0; i < records.size(); ++i) {
            addToIndex(i);
        }
    }

    vector<size_t> findMatches(const string& field, const string& value,
                               bool useIndex) const {
        vector<size_t> matches;

        if (useIndex && !indexedField.empty() && field == indexedField) {
            auto found = index.find(value);
            if (found != index.end()) {
                return found->second;
            }
            return matches;
        }

        for (size_t i = 0; i < records.size(); ++i) {
            auto item = records[i].find(field);
            if (item != records[i].end() && item->second == value) {
                matches.push_back(i);
            }
        }

        return matches;
    }

    static void printRecords(const Table& data,
                             const vector<size_t>& positions) {
        if (positions.empty()) {
            cout << "No matching records found.\n";
            return;
        }

        // Collect every column that appears in the selected records.
        vector<string> columns;
        map<string, size_t> widths;

        for (size_t position : positions) {
            if (position >= data.size()) continue;

            for (const auto& field : data[position]) {
                if (!widths.count(field.first)) {
                    columns.push_back(field.first);
                    widths[field.first] = field.first.size();
                }
                widths[field.first] =
                    max(widths[field.first], field.second.size());
            }
        }

        if (columns.empty()) {
            cout << "No printable fields found.\n";
            return;
        }

        for (const string& column : columns) {
            cout << left << setw(static_cast<int>(widths[column] + 3))
                 << column;
        }
        cout << '\n';

        for (const string& column : columns) {
            cout << string(widths[column] + 3, '-');
        }
        cout << '\n';

        for (size_t position : positions) {
            if (position >= data.size()) continue;

            for (const string& column : columns) {
                auto field = data[position].find(column);
                string value = (field == data[position].end())
                                   ? ""
                                   : field->second;

                cout << left << setw(static_cast<int>(widths[column] + 3))
                     << value;
            }
            cout << '\n';
        }

        cout << positions.size() << " record(s) displayed.\n";
    }

    void selectAll() const {
        if (records.empty()) {
            cout << "The table is empty.\n";
            return;
        }

        vector<size_t> positions;
        for (size_t i = 0; i < records.size(); ++i) {
            positions.push_back(i);
        }

        printRecords(records, positions);
    }

    void selectWhere(const string& field, const string& value) const {
        vector<size_t> matches = findMatches(field, value, true);

        if (!indexedField.empty() && field == indexedField) {
            cout << "[Index used on field: " << indexedField << "]\n";
        } else {
            cout << "[Linear scan used]\n";
        }

        printRecords(records, matches);
    }

    void insertRecord(const Record& newRecord) {
        records.push_back(newRecord);
        addToIndex(records.size() - 1);
        cout << "Record inserted successfully.\n";
    }

    void updateWhere(const string& conditionField,
                     const string& conditionValue,
                     const Record& changes) {
        vector<size_t> matches =
            findMatches(conditionField, conditionValue, true);

        if (matches.empty()) {
            cout << "No matching records to update.\n";
            return;
        }

        for (size_t position : matches) {
            for (const auto& change : changes) {
                if (!indexedField.empty() && change.first == indexedField) {
                    auto oldField = records[position].find(indexedField);
                    if (oldField != records[position].end()) {
                        removeFromIndex(position, oldField->second);
                    }
                }

                records[position][change.first] = change.second;

                if (!indexedField.empty() && change.first == indexedField) {
                    addToIndex(position);
                }
            }
        }

        cout << matches.size() << " record(s) updated successfully.\n";
    }

    void deleteWhere(const string& field, const string& value) {
        size_t oldSize = records.size();

        Table remaining;
        remaining.reserve(records.size());

        for (const Record& record : records) {
            auto item = record.find(field);

            bool isMatch = (item != record.end() && item->second == value);
            if (!isMatch) {
                remaining.push_back(record);
            }
        }

        size_t deleted = oldSize - remaining.size();
        records.swap(remaining);

        // Deletion changes vector positions, so rebuild all index positions.
        rebuildIndex();

        cout << deleted << " record(s) deleted.\n";
    }

    bool saveTable() const {
        ofstream output(dataFile);

        if (!output) {
            cerr << "Error: Could not open " << dataFile
                 << " for saving.\n";
            return false;
        }

        // One record per line; fields are separated by ';'.
        for (const Record& record : records) {
            bool first = true;

            for (const auto& field : record) {
                if (!first) output << ';';
                output << field.first << '=' << field.second;
                first = false;
            }
            output << '\n';
        }

        if (!output.good()) {
            cerr << "Error: A problem occurred while writing the data file.\n";
            return false;
        }

        return true;
    }

    void loadTable() {
        ifstream input(dataFile);

        if (!input) {
            cout << "No previous data file found. Starting with an empty table.\n";
            return;
        }

        string line;
        size_t loaded = 0;
        size_t lineNumber = 0;

        while (getline(input, line)) {
            ++lineNumber;
            if (line.empty()) continue;

            Record record;
            stringstream lineStream(line);
            string part;
            bool valid = true;

            while (getline(lineStream, part, ';')) {
                string key, value;

                if (!parsePair(part, key, value) || record.count(key)) {
                    valid = false;
                    break;
                }

                record[key] = value;
            }

            if (valid && !record.empty()) {
                records.push_back(record);
                ++loaded;
            } else {
                cerr << "Warning: Skipping invalid data at line "
                     << lineNumber << ".\n";
            }
        }

        rebuildIndex();
        cout << loaded << " record(s) loaded from " << dataFile << ".\n";
    }

    void buildIndex(const string& field) {
        if (!validKey(field)) {
            cout << "Invalid field name. Use letters, digits or underscore.\n";
            return;
        }

        indexedField = field;
        rebuildIndex();

        size_t indexedRecords = 0;
        for (const auto& bucket : index) {
            indexedRecords += bucket.second.size();
        }

        cout << "Hash index created on field '" << indexedField << "'.\n";
        cout << indexedRecords << " record(s) included in the index.\n";
        cout << "Records without this field are not included.\n";
    }

    void runBenchmark(size_t recordCount) const {
        if (recordCount < 1000) {
            cout << "Use at least 1000 records for the benchmark.\n";
            return;
        }

        if (recordCount > 1000000) {
            cout << "For this demo, the maximum is 1,000,000 records.\n";
            return;
        }

        Table sample;
        sample.reserve(recordCount);

        for (size_t i = 0; i < recordCount; ++i) {
            Record record;
            record["name"] = "User" + to_string(i);
            record["department"] = "D" + to_string(i % 10);
            record["age"] = to_string(18 + (i % 15));
            sample.push_back(move(record));
        }

        unordered_map<string, vector<size_t>> sampleIndex;
        sampleIndex.reserve(recordCount);

        for (size_t i = 0; i < sample.size(); ++i) {
            sampleIndex[sample[i].at("name")].push_back(i);
        }

        const string target = "User" + to_string(recordCount - 1);
        const size_t repetitions = 200;
        size_t linearMatches = 0;
        size_t indexedMatches = 0;

        auto linearStart = chrono::high_resolution_clock::now();

        for (size_t repeat = 0; repeat < repetitions; ++repeat) {
            for (size_t i = 0; i < sample.size(); ++i) {
                if (sample[i].at("name") == target) {
                    ++linearMatches;
                }
            }
        }

        auto linearEnd = chrono::high_resolution_clock::now();

        auto indexedStart = chrono::high_resolution_clock::now();

        for (size_t repeat = 0; repeat < repetitions; ++repeat) {
            auto found = sampleIndex.find(target);
            if (found != sampleIndex.end()) {
                indexedMatches += found->second.size();
            }
        }

        auto indexedEnd = chrono::high_resolution_clock::now();

        auto linearTime =
            chrono::duration_cast<chrono::microseconds>(
                linearEnd - linearStart).count();

        auto indexedTime =
            chrono::duration_cast<chrono::microseconds>(
                indexedEnd - indexedStart).count();

        cout << "\n========== LOOKUP BENCHMARK ==========\n";
        cout << "Records: " << recordCount << '\n';
        cout << "Search target: " << target << '\n';
        cout << "Queries per method: " << repetitions << '\n';
        cout << "Linear scan time: " << linearTime << " microseconds\n";
        cout << "Indexed lookup time: " << indexedTime << " microseconds\n";
        cout << "Linear matches counted: " << linearMatches << '\n';
        cout << "Indexed matches counted: " << indexedMatches << '\n';

        if (indexedTime > 0) {
            double speedup = static_cast<double>(linearTime) /
                             static_cast<double>(indexedTime);
            cout << fixed << setprecision(2)
                 << "Observed speed ratio: " << speedup << "x\n";
        } else {
            cout << "Indexed lookup completed below the microsecond "
                    "measurement resolution.\n";
        }

        cout << "Note: Results depend on hardware, compiler and system load.\n";
        cout << "Index construction time is not included in query timings.\n";
        cout << "======================================\n";
    }

    static void printHelp() {
        cout << "\n========== DATAVAULT COMMANDS ==========\n";
        cout << "INSERT name=Asha age=21\n";
        cout << "    Insert a record using one or more key=value pairs.\n\n";

        cout << "SELECT ALL\n";
        cout << "    Display every record.\n\n";

        cout << "SELECT WHERE name=Asha\n";
        cout << "    Display records matching one condition.\n";
        cout << "    Uses the index if name is the indexed field.\n\n";

        cout << "UPDATE WHERE name=Asha SET age=22\n";
        cout << "    Update one or more fields in matching records.\n\n";

        cout << "DELETE WHERE name=Asha\n";
        cout << "    Delete every record matching the condition.\n\n";

        cout << "INDEX name\n";
        cout << "    Build or switch the hash index to the given field.\n\n";

        cout << "BENCHMARK\n";
        cout << "BENCHMARK 50000\n";
        cout << "    Compare linear and indexed lookup on generated records.\n\n";

        cout << "HELP\n";
        cout << "    Display this command list.\n\n";

        cout << "QUIT\n";
        cout << "    Save the database and exit.\n";
        cout << "========================================\n";
        cout << "Syntax note: keys use letters/digits/underscore. Values must be "
                "single tokens without spaces, ';' or '='.\n";
    }

public:
    DataVault() {
        loadTable();
    }

    void run() {
        cout << "\nWelcome to DataVault - A Simple In-Memory Database Engine\n";
        cout << "Type HELP to see available commands.\n";

        string line;

        while (true) {
            cout << "\nDataVault> ";

            if (!getline(cin, line)) {
                cout << "\nInput closed. Saving database...\n";
                if (saveTable()) cout << "Data saved successfully.\n";
                break;
            }

            vector<string> tokens = splitWhitespace(line);

            if (tokens.empty()) continue;

            const string& command = tokens[0];

            if (command == "HELP") {
                if (tokens.size() != 1) {
                    cout << "Usage: HELP\n";
                } else {
                    printHelp();
                }
            } else if (command == "QUIT") {
                if (tokens.size() != 1) {
                    cout << "Usage: QUIT\n";
                    continue;
                }

                if (saveTable()) {
                    cout << "Database saved to " << dataFile << ".\n";
                }
                cout << "Goodbye!\n";
                break;
            } else if (command == "INSERT") {
                Record fields;
                string error;

                if (!parsePairs(tokens, 1, fields, error)) {
                    cout << "Error: " << error << '\n';
                } else {
                    insertRecord(fields);
                }
            } else if (command == "SELECT") {
                if (tokens.size() == 2 && tokens[1] == "ALL") {
                    selectAll();
                } else if (tokens.size() == 3 && tokens[1] == "WHERE") {
                    string field, value;

                    if (!parsePair(tokens[2], field, value)) {
                        cout << "Error: Use SELECT WHERE field=value\n";
                    } else {
                        selectWhere(field, value);
                    }
                } else {
                    cout << "Usage: SELECT ALL OR SELECT WHERE field=value\n";
                }
            } else if (command == "UPDATE") {
                if (tokens.size() < 5 || tokens[1] != "WHERE") {
                    cout << "Usage: UPDATE WHERE field=value SET field2=value2\n";
                    continue;
                }

                auto setPosition = find(tokens.begin() + 2, tokens.end(), "SET");

                if (setPosition == tokens.end() || setPosition == tokens.begin() + 2 ||
                    setPosition + 1 == tokens.end()) {
                    cout << "Usage: UPDATE WHERE field=value SET field2=value2\n";
                    continue;
                }

                string conditionField, conditionValue;
                if (!parsePair(tokens[2], conditionField, conditionValue)) {
                    cout << "Error: Invalid WHERE condition. Use field=value.\n";
                    continue;
                }

                vector<string> changeTokens(setPosition + 1, tokens.end());
                Record changes;
                string error;

                if (!parsePairs(changeTokens, 0, changes, error)) {
                    cout << "Error: " << error << '\n';
                } else {
                    updateWhere(conditionField, conditionValue, changes);
                }
            } else if (command == "DELETE") {
                if (tokens.size() != 3 || tokens[1] != "WHERE") {
                    cout << "Usage: DELETE WHERE field=value\n";
                    continue;
                }

                string field, value;
                if (!parsePair(tokens[2], field, value)) {
                    cout << "Error: Use DELETE WHERE field=value\n";
                } else {
                    deleteWhere(field, value);
                }
            } else if (command == "INDEX") {
                if (tokens.size() != 2) {
                    cout << "Usage: INDEX field\n";
                } else {
                    buildIndex(tokens[1]);
                }
            } else if (command == "BENCHMARK") {
                size_t count = 10000;

                if (tokens.size() > 2) {
                    cout << "Usage: BENCHMARK [number_of_records]\n";
                    continue;
                }

                if (tokens.size() == 2) {
                    try {
                        size_t parsed = stoull(tokens[1]);
                        count = parsed;
                    } catch (...) {
                        cout << "Error: Please provide a valid positive number.\n";
                        continue;
                    }
                }

                runBenchmark(count);
            } else {
                cout << "Unknown command. Type HELP to see supported commands.\n";
            }
        }
    }
};

int main() {
    DataVault database;
    database.run();
    return 0;
}
