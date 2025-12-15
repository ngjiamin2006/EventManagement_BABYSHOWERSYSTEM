#include "Utils.h"   
#include "EventMonitoring.h"
#include "EventRegistration.h"
#include <iostream>
#include <vector>
#include <string>
#include <regex>
#include <limits>
#include <sstream>
#include <chrono>
#include <ctime>
#include <algorithm>
#include <cctype> //Toupper
using namespace std;

// =================== Using ==================
// =============== UX ==============
void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

void pause() {
    cout << "\nPress [ENTER] to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush all leftover chars until newline
    cin.get();
    clearScreen();
}

bool hostOwnsEvent(const EventSchedule& e, const string& hostID) {
    return e.host.userID == hostID;
}

// =============== File Helper ==============
vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    string token;
    stringstream ss(str);
    while (getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// =============== Validation ==============

void errorMessageNumber() {
    cout << "\nPlease input correctly with number only." << endl;
}

void validFormat() {
    cout << "\nPlease enter the correct format ";
}

//bool checkPhone(const string& str) {
//    regex pattern("^01\\d- ?\\d{3,4} ?\\d{4}$"); // Eg: 012-3456 7890
//    return regex_match(str, pattern);
//}

bool checkPhone(const string& str) {
    // Matches 01X-YYYYYYY or 01X-YYYYYYYY (7 or 8 digits after hyphen)
    regex pattern("^01\\d-\\d{7,8}$");
    return regex_match(str, pattern);
}


bool checkDigit(const string& str) {
    if (str.empty()) {
        return false;
    }
    for (char c : str) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}

// ======================= Module helper ===================
string getMealStr(int n) {
    string mealChoices[] = { "Non-vegetarian", "Vegetarian", "Non-Halal", "Allergies", "Others" };
    int mealCount = sizeof(mealChoices) / sizeof(mealChoices[0]);
    if (n >= 1 && n <= mealCount) {
        return mealChoices[n - 1];
    }
    return "Invalid";
}

int findCreatedEventByID(const vector<EventSchedule>& events, string msg) {
    string input;
    int index = -1;
    do {
        cout << msg;
        cin >> input;
        if (input == "0") return -1;
        if (!input.empty()) {
            int i = getEventIndexByID(events, input);
            if (i != -1) {
                return i;
            }

        }
        cout << "Invalid ID. Try again or enter 0 to cancel.\n";
    } while (true);
}

int chooseOneToFive(const string& msg) {
    string input;
    int choice;
    bool valid = false;
    do {
        cout << msg;
        cin >> input;
        valid = checkDigit(input) && stoi(input) >= 1 && stoi(input) <= 5;
        if (!valid) {
            errorMessageNumber();
        }
    } while (!valid);
    choice = stoi(input);
    return choice;
}

string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = text.find_last_not_of(" \t\n\r");
    return text.substr(first, last - first + 1);
}

string toLower(const string& text) {
    string result = text;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Enhanced input validation functions
int getValidIntegerInput(const string& prompt, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minValue && value <= maxValue) {
                clearInputBuffer(); // Clear any remaining characters
                return value;
            }
            else {
                cout << "Please enter a value between " << minValue << " and " << maxValue << "." << endl;
            }
        }
        else {
            cout << "Invalid input! Please enter a valid number." << endl;
            clearInputBuffer();
        }
    }
}

double getValidDoubleInput(const string& prompt, double minValue) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minValue) {
                clearInputBuffer();
                return value;
            }
            else {
                cout << "Please enter a value of at least " << minValue << "." << endl;
            }
        }
        else {
            cout << "Invalid input! Please enter a valid number." << endl;
            clearInputBuffer();
        }
    }
}

char getValidYesNoInput(const string& prompt) {
    char choice;
    while (true) {
        cout << prompt;
        if (cin >> choice) {
            choice = tolower(choice);
            if (choice == 'y' || choice == 'n') {
                clearInputBuffer();
                return choice;
            }
        }
        cout << "Invalid input! Please enter 'y' for yes or 'n' for no." << endl;
        clearInputBuffer();
    }
}

string getValidDateInput(const string& prompt) {
    string date;
    regex datePattern(R"(^\d{4}-\d{2}-\d{2}$)");

    while (true) {
        cout << prompt;
        if (cin >> date) {
            if (regex_match(date, datePattern)) {
                clearInputBuffer();
                return date;
            }
        }
        cout << "Invalid date format! Please use YYYY-MM-DD format." << endl;
        clearInputBuffer();
    }
}

bool isValidVenueID(int venueId, vector<Venue> venueList) {
    for (const auto& venue : venueList) {
        if (venue.venueID == venueId) {
            return true;
        }
    }
    return false;
}

bool isVenueBooked(const string& date, int venueId) {
    ifstream file("bookings.txt");
    if (!file.is_open()) return false;
    string bookedDate;
    int bookedVenueId;
    while (file >> bookedDate >> bookedVenueId) {
        if (bookedDate == date && bookedVenueId == venueId) {
            return true;
        }
        string skip;
        getline(file, skip);
    }
    return false;
}
