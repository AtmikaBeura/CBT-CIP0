#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>
#include <algorithm>

using namespace std;

// Trim helpers
static inline string ltrim(const string &s) {
    size_t i = 0;
    while (i < s.size() && isspace((unsigned char)s[i])) ++i;
    return s.substr(i);
}
static inline string rtrim(const string &s) {
    if (s.empty()) return s;
    size_t i = s.size();
    while (i > 0 && isspace((unsigned char)s[i-1])) --i;
    return s.substr(0, i);
}
static inline string trim(const string &s) { return rtrim(ltrim(s)); }

// Split a CSV-ish line by comma and trim tokens
vector<string> splitByComma(const string &line) {
    vector<string> tokens;
    string token;
    stringstream ss(line);
    while (getline(ss, token, ',')) {
        tokens.push_back(trim(token));
    }
    return tokens;
}

class Student {
    int rollNo;
    string name;
    int age;
    float marks;

public:
    Student(): rollNo(0), age(0), marks(0.0f) {}

    void input() {
        cout << "Enter Roll No: ";
        while (!(cin >> rollNo)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid roll number. Enter an integer: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Name: ";
        getline(cin, name);
        // prevent commas in name (would break our CSV)
        for (char &c : name) if (c == ',') c = ' ';

        cout << "Enter Age: ";
        while (!(cin >> age)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid age. Enter an integer: ";
        }

        cout << "Enter Marks: ";
        while (!(cin >> marks)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid marks. Enter a number: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void display() const {
        cout << left << setw(10) << rollNo
             << setw(25) << name
             << setw(10) << age
             << setw(10) << marks << '\n';
    }

    int getRollNo() const { return rollNo; }

    void saveToFile(const string &filename = "students.txt") const {
        ofstream fout(filename, ios::app);
        if (!fout) {
            cerr << "Unable to open " << filename << " for writing.\n";
            return;
        }
        // Write as CSV: roll,name,age,marks
        fout << rollNo << ',' << name << ',' << age << ',' << marks << '\n';
    }

    // Read and print all records safely
    static void displayAll(const string &filename = "students.txt") {
        ifstream fin(filename);
        if (!fin) {
            cout << "No student records found (file does not exist).\n";
            return;
        }

        cout << left << setw(10) << "RollNo"
             << setw(25) << "Name"
             << setw(10) << "Age"
             << setw(10) << "Marks" << '\n';
        cout << string(60, '-') << '\n';

        string line;
        while (getline(fin, line)) {
            if (trim(line).empty()) continue; // skip blank lines

            auto tokens = splitByComma(line);
            if (tokens.size() < 4) continue; // skip malformed lines

            // tokens[0] -> roll, tokens[1] -> name, tokens[2] -> age, tokens[3] -> marks
            try {
                int r = stoi(tokens[0]);
                string n = tokens[1];
                int a = stoi(tokens[2]);
                float m = stof(tokens[3]);
                cout << left << setw(10) << r
                     << setw(25) << n
                     << setw(10) << a
                     << setw(10) << m << '\n';
            } catch (const invalid_argument &) {
                // skip lines where conversion fails
                continue;
            } catch (const out_of_range &) {
                // skip lines where numeric value is out-of-range
                continue;
            }
        }
    }

    // Search by roll no
    static void searchByRoll(int roll, const string &filename = "students.txt") {
        ifstream fin(filename);
        if (!fin) {
            cout << "No student records found (file does not exist).\n";
            return;
        }

        string line;
        bool found = false;
        while (getline(fin, line)) {
            if (trim(line).empty()) continue;

            auto tokens = splitByComma(line);
            if (tokens.size() < 4) continue;

            try {
                int r = stoi(tokens[0]);
                if (r != roll) continue;
                string n = tokens[1];
                int a = stoi(tokens[2]);
                float m = stof(tokens[3]);

                cout << "Record Found:\n";
                cout << left << setw(10) << "RollNo"
                     << setw(25) << "Name"
                     << setw(10) << "Age"
                     << setw(10) << "Marks" << '\n';
                cout << string(60, '-') << '\n';
                cout << left << setw(10) << r
                     << setw(25) << n
                     << setw(10) << a
                     << setw(10) << m << '\n';
                found = true;
                break;
            } catch (...) {
                continue;
            }
        }

        if (!found) cout << "No record found with Roll No " << roll << '\n';
    }
};

int main() {
    int choice;
    do {
        cout << "\n===== Student Record Management System =====\n";
        cout << "1. Add Student Record\n";
        cout << "2. Display All Records\n";
        cout << "3. Search by Roll No\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number (1-4): ";
        }

        switch (choice) {
            case 1: {
                Student s;
                s.input();
                s.saveToFile();
                cout << "Record saved successfully!\n";
                break;
            }
            case 2:
                Student::displayAll();
                break;
            case 3: {
                int roll;
                cout << "Enter Roll No to search: ";
                while (!(cin >> roll)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Enter an integer roll number: ";
                }
                Student::searchByRoll(roll);
                break;
            }
            case 4:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } while (choice != 4);

    return 0;
}