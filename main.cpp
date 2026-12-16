// Bank Management: start reading at main() to see how menu choices call the functions below.
#include <algorithm>
#include <chrono>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
namespace fs = std::filesystem;
using Clock = chrono::steady_clock;

// One customer has five fields. The balance uses whole paise: INR 12.50 is stored as 1250.
struct Customer {
    string id, dob, gender, location;
    long long paise;
};

using Customers = vector<Customer>;
// An index stores positions in the customer list. For example, rows[order[0]] is the first customer in sorted order.
using Index = vector<size_t>;
const fs::path dataset = "accounts.csv";
const string header = "CustomerID,CustomerDOB,CustGender,CustLocation,CustAccountBalance";

// Read the whole input line so a location like NEW DELHI stays together.
string ask(const string& prompt) {
    cout << prompt << "> ";
    string answer;
    if (!getline(cin, answer)) throw runtime_error("Input closed.");
    return answer;
}

// Use the same capitalization for stored IDs and lookup values.
string uppercase(string value) {
    for (char& c : value) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    return value;
}

// Check the typed amount and convert its rupees and decimal digits into whole paise.
long long parseBalance(string text) {
    size_t dot = text.find('.');
    string whole = text.substr(0, dot);
    string fraction = dot == string::npos ? "" : text.substr(dot + 1);
    if (whole.empty() || whole.find_first_not_of("0123456789") != string::npos ||
        fraction.find_first_not_of("0123456789") != string::npos ||
        fraction.size() > 2 || (dot != string::npos && fraction.empty()))
        throw runtime_error("Enter a nonnegative INR balance with up to two decimal places.");
    fraction.resize(2, '0');
    return stoll(whole + fraction);
}

// Convert stored paise back to rupees with two decimal places for display or saving.
string balanceText(long long paise) {
    return to_string(paise / 100) + "." + to_string(100 + paise % 100).substr(1);
}

// Locations can contain commas, so commas inside quoted fields belong to the location.
vector<string> splitCsv(const string& line) {
    vector<string> fields;
    string field;
    bool quoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (quoted && i + 1 < line.size() && line[i + 1] == '"') {
                field += '"';
                ++i;
            } else quoted = !quoted;
        } else if (c == ',' && !quoted) {
            fields.push_back(field);
            field.clear();
        } else field += c;
    }
    if (quoted) throw runtime_error("Unclosed CSV quote.");
    fields.push_back(field);
    return fields;
}

// Quote fields containing commas or quotation marks so they can be read back correctly.
string csvField(const string& s) {
    if (s.find_first_of(",\"") == string::npos) return s;
    string result = "\"";
    for (char c : s) {
        result += c;
        if (c == '"') result += c;
    }
    return result + '"';
}

// Write one customer in the same five-column order expected by load().
void writeCustomer(ostream& out, const Customer& c) {
    out << csvField(c.id) << ',' << csvField(c.dob) << ',' << csvField(c.gender)
        << ',' << csvField(c.location) << ',' << balanceText(c.paise) << '\n';
}

// Read the header and build one Customer per row. The set tracks IDs already seen.
Customers load() {
    ifstream file(dataset);
    string line;
    if (!getline(file, line)) throw runtime_error("Cannot read the customer dataset.");
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != header) throw runtime_error("Expected five customer columns.");
    Customers rows;
    set<string> ids;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        auto fields = splitCsv(line);
        if (fields.size() != 5) throw runtime_error("Expected five fields per row.");
        string id = uppercase(fields[0]);
        if (id.empty() || !ids.insert(id).second) throw runtime_error("Empty or duplicate ID.");
        rows.push_back({id, fields[1], fields[2], fields[3], parseBalance(fields[4])});
    }
    if (file.bad()) throw runtime_error("Dataset read failed.");
    return rows;
}

// Save successful edits to the active dataset so they are available after a restart.
void save(const Customers& rows) {
    // Finish writing the whole file before replacing the active dataset.
    ofstream file("accounts.tmp");
    file.exceptions(ios::failbit | ios::badbit);
    file << header << '\n';
    for (const Customer& c : rows) writeCustomer(file, c);
    file.close();
    std::error_code error;
    fs::rename("accounts.tmp", dataset, error);
    if (error) throw runtime_error("Could not save changes. Close the dataset if it is open and try again.");
}

// Check IDs one at a time. Returning rows.size() means the search reached the end without a match.
size_t linearSearch(const Customers& rows, const string& id) {
    for (size_t i = 0; i < rows.size(); ++i)
        if (rows[i].id == id) return i;
    return rows.size();
}

// Accept the gender codes used in this dataset, including an empty entry.
string readGender() {
    string g = uppercase(ask("Gender (M/F/T or blank)"));
    if (g != "" && g != "M" && g != "F" && g != "T") throw runtime_error("Invalid gender.");
    return g;
}

// Menu 1-3: find the entered ID, then add, delete, or update that customer.
void edit(Customers& rows, string choice) {
    string id = uppercase(ask("Customer ID"));
    size_t pos = linearSearch(rows, id);
    // Add needs an unused ID. Delete and update both need an existing ID.
    if (choice == "1") {
        if (pos != rows.size()) throw runtime_error("Duplicate account.");
        if (id.empty() || id.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") != string::npos)
            throw runtime_error("Use letters and digits for the ID.");
        Customer customer{id, ask("Date of birth"), readGender(), ask("Location"), parseBalance(ask("Balance INR"))};
        rows.push_back(customer);
    } else {
        if (pos == rows.size()) throw runtime_error("Customer not found.");
        if (choice == "2") rows.erase(rows.begin() + pos);
        else {
            string field = ask("Update: 1 DOB, 2 gender, 3 location, 4 balance");
            if (field == "1") rows[pos].dob = ask("New DOB");
            else if (field == "2") rows[pos].gender = readGender();
            else if (field == "3") rows[pos].location = ask("New location");
            else if (field == "4") rows[pos].paise = parseBalance(ask("New balance INR"));
            else throw runtime_error("Unknown field.");
        }
    }
}

// Each index entry is a position in rows. Compare the customer IDs at those positions.
// Merge sort: sort the left and right halves, then combine them in ID order.
void mergeSort(Index& order, Index& buffer, size_t first, size_t end, const Customers& rows) {
    if (end - first < 2) return;
    size_t middle = first + (end - first) / 2;
    mergeSort(order, buffer, first, middle, rows);
    mergeSort(order, buffer, middle, end, rows);
    // Each pointer tracks the next unused entry in its half. Copy the smaller ID into the buffer.
    size_t left = first, right = middle;
    for (size_t i = first; i < end; ++i) {
        if (right == end || (left < middle && rows[order[left]].id <= rows[order[right]].id))
            buffer[i] = order[left++];
        else buffer[i] = order[right++];
    }
    copy(buffer.begin() + first, buffer.begin() + end, order.begin() + first);
}

// Quicksort: choose a pivot ID and swap entries until the smaller and larger IDs are on opposite sides.
void quickSort(Index& order, int first, int last, const Customers& rows) {
    while (first < last) {
        int left = first, right = last;
        string pivot = rows[order[first + (last - first) / 2]].id;
        while (left <= right) {
            while (rows[order[left]].id < pivot) ++left;
            while (rows[order[right]].id > pivot) --right;
            if (left <= right) {
                swap(order[left], order[right]);
                ++left;
                --right;
            }
        }
        // Recurse on the smaller half to keep the call stack short.
        if (right - first < last - left) {
            quickSort(order, first, right, rows);
            first = left;
        } else {
            quickSort(order, left, last, rows);
            last = right;
        }
    }
}

// Start with every row position in file order: 0, 1, 2, and so on.
Index positions(size_t count) {
    Index result(count);
    iota(result.begin(), result.end(), size_t{0});
    return result;
}

// Build the sorted positions once so repeated binary searches can reuse them.
Index searchIndex(const Customers& rows) {
    Index order = positions(rows.size()), buffer(rows.size());
    mergeSort(order, buffer, 0, order.size(), rows);
    return order;
}

// Compare the target ID with the middle ID. Each comparison eliminates half of the remaining range.
size_t binarySearch(const Customers& rows, const Index& order, const string& id) {
    size_t left = 0, right = order.size();
    while (left < right) {
        size_t middle = left + (right - left) / 2;
        size_t pos = order[middle];
        if (rows[pos].id == id) return pos;
        if (rows[pos].id < id) left = middle + 1;
        else right = middle;
    }
    return rows.size();
}

// Convert the difference between two clock readings to milliseconds.
double milliseconds(Clock::time_point start, Clock::time_point end) {
    return chrono::duration<double, milli>(end - start).count();
}

// Menu 4: run both searches for the same customer, time each one, and show the matching record.
void search(const Customers& rows, const Index& order) {
    string id = uppercase(ask("Customer ID"));
    auto start = Clock::now();
    size_t linear = linearSearch(rows, id);
    auto middle = Clock::now();
    size_t binary = binarySearch(rows, order, id);
    auto end = Clock::now();
    if (linear != binary) throw runtime_error("Search results disagree.");
    string result = linear == rows.size() ? "No match for " + id : "Found " + rows[linear].id;
    cout << fixed << setprecision(6)
         << "Linear search | " << result << " | O(n) | " << milliseconds(start, middle) << " ms\n"
         << "Binary search | " << result << " | O(log n) | " << milliseconds(middle, end) << " ms\n";
    if (linear == rows.size()) return;
    const Customer& c = rows[linear];
    cout << "Customer ID: " << c.id << "\nDate of birth: " << c.dob
         << "\nGender: " << (c.gender.empty() ? "(blank)" : c.gender)
         << "\nLocation: " << (c.location.empty() ? "(blank)" : c.location)
         << "\nBalance (INR): " << balanceText(c.paise) << '\n';
}

// Menu 5: give merge sort, quicksort, and heapsort identical input and compare the results.
void compareSorts(const Customers& rows) {
    Index input = positions(rows.size());
    mt19937 generator(42);
    shuffle(input.begin(), input.end(), generator); // Same starting order for all three.
    Index merged = input, quick = input, heap = input, buffer(rows.size());
    auto lessID = [&](size_t a, size_t b) { return rows[a].id < rows[b].id; };
    auto start = Clock::now();
    mergeSort(merged, buffer, 0, merged.size(), rows);
    auto afterMerge = Clock::now();
    quickSort(quick, 0, static_cast<int>(quick.size()) - 1, rows);
    auto afterQuick = Clock::now();
    // Heapsort uses the largest ID at the top of the heap to fill the sorted positions from the end.
    make_heap(heap.begin(), heap.end(), lessID);
    sort_heap(heap.begin(), heap.end(), lessID);
    auto afterHeap = Clock::now();
    // Check that all three methods agree and that the resulting IDs are in ascending order.
    if (merged != quick || merged != heap || !is_sorted(merged.begin(), merged.end(), lessID))
        throw runtime_error("Sort verification failed.");
    cout << fixed << setprecision(3)
         << "Merge sort: O(n log n) | " << milliseconds(start, afterMerge) << " ms\n"
         << "Quick sort: O(n log n) average | " << milliseconds(afterMerge, afterQuick) << " ms\n"
         << "Heap sort: O(n log n) | " << milliseconds(afterQuick, afterHeap) << " ms\n";
    ofstream file("sorted_customers.csv");
    file.exceptions(ios::failbit | ios::badbit);
    file << header << '\n';
    for (size_t pos : merged) writeCustomer(file, rows[pos]);
    file.close();
    cout << "Sorted " << merged.size() << " customers by ID.\n";
}

// Give an overview immediately, then let the user inspect any individual location.
// Menu 6, Location: count customers and sum their balances for each recorded location.
void locationOverview(const Customers& rows) {
    struct Summary {
        size_t count = 0;
        long double totalPaise = 0;
    };
    map<string, Summary> groups;
    size_t missing = 0;
    for (const Customer& c : rows) {
        if (c.location.empty()) {
            ++missing;
            continue;
        }
        Summary& group = groups[uppercase(c.location)];
        ++group.count;
        group.totalPaise += c.paise;
    }
    cout << "Location statistics\nTotal accounts: " << rows.size()
         << "\nDistinct recorded locations: " << groups.size()
         << "\nAccounts with blank location: " << missing << '\n';
    vector<string> names;
    for (const auto& entry : groups) names.push_back(entry.first);
    sort(names.begin(), names.end(), [&](const string& a, const string& b) {
        if (groups.at(a).count == groups.at(b).count) return a < b;
        return groups.at(a).count > groups.at(b).count;
    });
    cout << "Largest locations by account count\nLocation | Accounts | Average balance (INR)\n";
    for (size_t i = 0; i < min(size_t{5}, names.size()); ++i) {
        const Summary& group = groups.at(names[i]);
        cout << names[i] << " | " << group.count << " | " << fixed << setprecision(2)
             << group.totalPaise / group.count / 100 << '\n';
    }
}

// Menu 6: choose location or gender, then count matching customers and calculate their average balance.
void statistics(const Customers& rows) {
    string choice = ask("Bank Statistics: 1 Location, 2 Gender");
    if (choice != "1" && choice != "2") throw runtime_error("Unknown category.");
    bool byGender = choice == "2";
    if (!byGender) locationOverview(rows);
    string target = uppercase(ask(byGender ? "Gender (Enter for blank)" : "Location (Enter for blank)"));
    string filename = byGender ? "gender_matches.csv" : "location_matches.csv";
    ofstream matches(filename);
    matches.exceptions(ios::failbit | ios::badbit);
    matches << header << '\n';
    map<string, size_t> counts;
    size_t found = 0;
    long double totalPaise = 0;
    for (const Customer& c : rows) {
        string group = uppercase(byGender ? c.gender : c.location);
        // Count every gender group. Only the selected group contributes to the average below.
        if (byGender) ++counts[group];
        if (group == target) {
            writeCustomer(matches, c);
            ++found;
            totalPaise += c.paise;
        }
    }
    matches.close();
    if (byGender)
        for (const auto& entry : counts)
            cout << (entry.first.empty() ? "(blank)" : entry.first) << ": " << entry.second << '\n';
    cout << "Matching customers: " << found  << '\n';
    if (found) cout << fixed << setprecision(2) << "Average balance INR: " << totalPaise / found / 100 << '\n';
    else cout << "Average balance unavailable.\n";
}

// Program entry point: load the dataset, prepare the search index, and repeat the menu until Exit.
int main() {
    try {
        Customers rows = load();
        Index order = searchIndex(rows); // Build once and refresh after edits.
        cout << "Loaded " << rows.size() << " customers." << '\n';
        while (cin) {
            cout << "\n1 Add   2 Delete   3 Update   4 Search   5 Sort   6 Bank Statistics   7 Exit\n";
            string choice = ask("Choice");
            if (choice == "7" || choice == "0") break;
            try {
                if (choice == "1" || choice == "2" || choice == "3") {
                    // Edit a copy. Only switch to it after validation and saving both succeed.
                    Customers changed = rows;
                    edit(changed, choice);
                    Index newOrder = searchIndex(changed);
                    save(changed);
                    rows.swap(changed);
                    order.swap(newOrder);
                    cout << "Saved " << rows.size() << " customers." << '\n';
                } else if (choice == "4") search(rows, order);
                else if (choice == "5") compareSorts(rows);
                else if (choice == "6") statistics(rows);
                else cout << "Unknown option.\n";
            } catch (const exception& e) {
                cout << "Error: " << e.what() << '\n';
            }
        }
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}
