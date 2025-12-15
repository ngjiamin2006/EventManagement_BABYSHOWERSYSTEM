#include <iostream>
#include <sstream>
#include <iomanip>
#include <fstream>
#include "EventRegistration.h"
#include "Utils.h"
using namespace std;

//Otherwise of event location, event time, event date, event details, included the vendors those are under mine 

// ---------- Helper Functions ----------
string getRegisteredPaxStr(const vector<Registration>& regs, const string& eventID) {
    for (const auto& r : regs) {
        if (r.eventID == eventID) {
            return r.participants.empty() ? "Empty" : to_string(r.participants.size());
        }
    }
    return "Empty"; // No registration yet
}

vector<EventSchedule> getFilterEvent(const vector<EventSchedule>& events, const string& loggedInUserID) {
    vector<EventSchedule> filteredEvents;
    if (loggedInUserID == "STAFF" || loggedInUserID.empty()) {
        filteredEvents = events;
    }
    else {
        for (const auto& e : events) {
            if (hostOwnsEvent(e, loggedInUserID))
                filteredEvents.push_back(e);
        }
    }
    return filteredEvents;
}

void inputMealAndAllergy(Participant& p) {
    string mealInput;
    set<int> selections;

    while (true) {
        selections.clear();
        cout << "Select meal options (e.g., 1 or 1,3, or 0 to skip): \n";
        for (int i = 0; i < 5; i++)
            cout << "[" << i + 1 << "] " << getMealStr(i + 1) << endl;

        cout << "Your choice: ";
        getline(cin, mealInput); 

        if (mealInput == "0") {
            cout << "No meals or allergies specified.\n";
            p.meal.clear(); 
            p.allergyDetails.clear(); 
            return;
        }

        stringstream ss(mealInput);
        string part;
        bool valid = true;
        while (getline(ss, part, ',')) {
            if (!checkDigit(part)) {
                valid = false;
                break;
            }
            int index = stoi(part);
            if (index < 1 || index > 5) {
                valid = false;
                break;
            }
            selections.insert(index);
        }

        if (!valid) {
            cout << "Invalid selection, try again.\n";
            continue;
        }
        break;
    }

    for (int sel : selections) {
        if (sel == 4) { // Allergies
            string allergyStr;
            cout << "Specify allergies (comma-separated, leave empty to skip): ";
            getline(cin, allergyStr);
            if (!allergyStr.empty()) {
                stringstream ss(allergyStr);
                string item;
                while (getline(ss, item, ',')) {
                    if (!item.empty()) p.allergyDetails.insert(item);
                }
                p.meal.push_back("Allergies");
            }
        }
        else if (sel == 5) { // Others
            string otherMeal;
            cout << "Specify other meal preference (leave empty to skip): ";
            getline(cin, otherMeal);
            if (!otherMeal.empty()) p.meal.push_back(otherMeal);
        }
        else {
            p.meal.push_back(getMealStr(sel));
        }
    }
}
// ---------- Read file ----------
void readRegistrationFile(const string& filename, vector<Registration>& regs) {
    regs.clear();
    ifstream infile(filename);
    if (!infile.is_open()) {
        cout << "Error opening file for reading: " << filename << endl;
        return;
    }

    string line;
    while (getline(infile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Registration r;
        string paxStr, participantsStr;

        getline(ss, r.eventID, '|');
        getline(ss, r.userID, '|');
        getline(ss, paxStr, '|');
        getline(ss, participantsStr);

        int pax = 0;
        try {
            pax = stoi(paxStr);
        }
        catch (...) {
            cout << "Invalid pax value in line: " << line << endl;
            continue;
        }

        stringstream pss(participantsStr);
        string pdata;
        while (getline(pss, pdata, ',')) {
            Participant p;
            p.isAttend = false;
            if (pdata == "-") {
                p.name = "-";
                p.contact = "-";
                p.meal.push_back("-");
                p.allergyDetails.insert("-");
                r.participants.push_back(p);
                continue;
            }

            stringstream detailsS(pdata);
            string name, contact, mealsStr;
            getline(detailsS, name, ';');
            getline(detailsS, contact, ';');
            getline(detailsS, mealsStr, ';');

            p.name = (name == "-" ? "" : name);
            p.contact = (contact == "-" ? "" : contact);

            if (!mealsStr.empty() && mealsStr != "-") {
                stringstream mealSS(mealsStr);
                string part;
                while (getline(mealSS, part, '/')) {
                    if (part.find("Allergies(") == 0) {
                        size_t start = part.find("(") + 1;
                        size_t end = part.find(")");
                        if (end != string::npos) {
                            string allergies = part.substr(start, end - start);
                            stringstream allergySS(allergies);
                            string allergy;
                            while (getline(allergySS, allergy, ',')) {
                                if (!allergy.empty() && allergy != "-") {
                                    p.allergyDetails.insert(allergy);
                                }
                            }
                            p.meal.push_back("Allergies");
                        }
                    }
                    else if (!part.empty() && part != "-") {
                        p.meal.push_back(part);
                    }
                }
            }
            if (p.meal.empty()) {
                p.meal.push_back("-");
                p.allergyDetails.insert("-");
            }

            r.participants.push_back(p);
        }

        while (r.participants.size() < pax) {
            Participant emptyP;
            emptyP.isAttend = false;
            emptyP.name = "-";
            emptyP.contact = "-";
            emptyP.meal.push_back("-");
            emptyP.allergyDetails.insert("-");
            r.participants.push_back(emptyP);
        }

        r.pax = pax;
        regs.push_back(r);
    }
    infile.close();
}
// ---------- Write file ----------
void writeRegistrationFile(const string& filename, const vector<Registration>& regs) {
    ofstream outfile(filename, ios::trunc);
    if (!outfile.is_open()) {
        cout << "Error opening file for writing: " << filename << endl;
        return;
    }

    for (const auto& r : regs) {
        outfile << r.eventID << "|" << r.userID << "|" << r.participants.size() << "|";
        for (int i = 0; i < r.participants.size(); i++) {
            const Participant& p = r.participants[i];
            if (p.name.empty() && p.contact.empty() && p.meal.empty() && p.allergyDetails.empty()) {
                outfile << "-"; 
            }
            else {
                outfile << (p.name.empty() ? "-" : p.name) << ";";
                outfile << (p.contact.empty() ? "-" : p.contact) << ";";
                if (p.meal.empty() || (p.meal.size() == 1 && p.meal[0] == "-")) {
                    outfile << "-";
                }
                else {
                    vector<string> meals;
                    for (const auto& m : p.meal) {
                        if (m != "Allergies" && m != "Others" && m != "-") {
                            meals.push_back(m);
                        }
                    }
                    for (int j = 0; j < meals.size(); j++) {
                        if (j != 0) outfile << "/";
                        outfile << meals[j];
                    }
                    if (!p.allergyDetails.empty() && !(p.allergyDetails.size() == 1 && *p.allergyDetails.begin() == "-")) {
                        if (!meals.empty()) outfile << "/";
                        outfile << "Allergies(";
                        bool first = true;
                        for (const auto& allergy : p.allergyDetails) {
                            if (allergy != "-") {
                                if (!first) outfile << ",";
                                outfile << allergy;
                                first = false;
                            }
                        }
                        outfile << ")";
                    }
                    else if (meals.empty()) {
                        outfile << "-";
                    }
                }
            }
            if (i < r.participants.size() - 1) outfile << ",";
        }
        outfile << "\n";
    }
    outfile.close();
}// ---------- Participants Manage ----------
void deleteParticipant(vector<Registration>& regs, const vector<EventSchedule>& events, const string& loggedInuserID) {
    vector<EventSchedule> filteredEvents = getFilterEvent(events, loggedInuserID);
    if (filteredEvents.empty()) { 
        cout << "No events available.\n"; 
        pause(); 
        return; 
    }

    displayEventsTable(filteredEvents, regs);

    int index = findCreatedEventByID(filteredEvents, "Enter Event ID to delete participants (0 to cancel): ");
    if (index == -1) return;
    clearScreen();
    showEventDetails(filteredEvents[index], {}, {}, regs, true);
    for (auto& r : regs) {
        //Found
        if (r.eventID == filteredEvents[index].eventId) {
            clearScreen();
            cout << "------------------------------------------------------------------------------------------" << endl;
            cout << "             Registered Participants for Event [ID: " << filteredEvents[index].eventId << "]" << endl;
            cout << "------------------------------------------------------------------------------------------" << endl;

            showEventDetails(filteredEvents[index], {}, {}, regs, false);
            string choice;


            do {
                cout << "Participants for Event: " << filteredEvents[index].eventId << endl;
                cout << "------------------------------------------------------------------------------------------" << endl;
                cout << left << setw(5) << "No"
                    << setw(20) << "Name"
                    << setw(15) << "Contact"
                    << setw(25) << "Meals"
                    << setw(20) << "Allergies" << endl;
                cout << "------------------------------------------------------------------------------------------" << endl;

                for (int i = 0; i < r.participants.size(); i++) {
                    const Participant& p = r.participants[i];

                    string meals = p.meal.empty() ? "-" : "";
                    for (int j = 0; j < p.meal.size(); j++) {
                        if (j != 0) meals += "/";
                        meals += p.meal[j];
                    }

                    string allergies = p.allergyDetails.empty() ? "-" : "";
                    bool first = true;
                    for (auto& a : p.allergyDetails) {
                        if (!first) allergies += ",";
                        allergies += a;
                        first = false;
                    }

                    cout << left << setw(5) << (i + 1)
                        << setw(20) << (p.name.empty() ? "-" : p.name)
                        << setw(15) << (p.contact.empty() ? "-" : p.contact)
                        << setw(25) << meals
                        << setw(20) << allergies << endl;
                }
                cout << "------------------------------------------------------------------------------------------" << endl;

                cout << "Select participant number to delete (0 to cancel): ";
                cin >> choice;
                if (!checkDigit(choice) || stoi(choice) < 0 || stoi(choice) > r.participants.size()) {
                    cout << "Invalid choice.\n";
                    pause();
                    continue;
                }
                else if (stoi(choice) == 0) return;
                else break;
            } while (true);

            int pIndex = stoi(choice) - 1;
            cout << "Deleting Guest #" << pIndex + 1 << " (" << (r.participants[pIndex].name.empty()? "-" : r.participants[pIndex].name) << ")\n";
            r.participants.erase(r.participants.begin() + pIndex);
            r.pax--;

            cout << "Participant deleted successfully.\n";
            pause();
            return;
        }
    }
    cout << "Event ID not found.\n";
    pause();
}

void editParticipant(vector<Registration>& regs, const vector<EventSchedule>& events, const string& loggedInuserID) {
    vector<EventSchedule> filteredEvents = getFilterEvent(events, loggedInuserID);
    vector<EventSchedule> registrationEligibleEvents;
    for (const auto& e : filteredEvents) {
        if (e.eventStatus == "Pending" || e.eventStatus == "Ongoing") {
            registrationEligibleEvents.push_back(e);
        }
    }
    if (registrationEligibleEvents.empty()) {
        cout << "No 'Pending' or 'Ongoing' events available to edit registrations.\n";
        pause();
        return;
    }

    displayEventsTable(registrationEligibleEvents, regs);
    int index = findCreatedEventByID(registrationEligibleEvents, "Enter Event ID to edit participants (0 to cancel): ");
    if (index == -1) return;
    clearScreen();
    showEventDetails(registrationEligibleEvents[index], {}, {}, regs, true);

    Registration* regPtr = nullptr;
    for (auto& r : regs) {
        if (r.eventID == registrationEligibleEvents[index].eventId) {
            regPtr = &r; break;
        }
    }

    if (!regPtr || regPtr->participants.empty()) {
        cout << "No participants available to edit for this event.\n";
        pause();
        return;
    }

    Registration& r = *regPtr;
    int pIndex;
    string choice;

    clearScreen();
    cout << "Participants for Event: " << registrationEligibleEvents[index].eventId << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
    cout << left << setw(5) << "No"
        << setw(20) << "Name"
        << setw(15) << "Contact"
        << setw(25) << "Meals"
        << setw(20) << "Allergies" << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < r.participants.size(); i++) {
        const Participant& p = r.participants[i];

        string meals = p.meal.empty() ? "-" : "";
        for (int j = 0; j < p.meal.size(); j++) {
            if (j != 0) meals += "/";
            meals += p.meal[j];
        }

        string allergies = p.allergyDetails.empty() ? "-" : "";
        bool first = true;
        for (auto& a : p.allergyDetails) {
            if (!first) allergies += ",";
            allergies += a;
            first = false;
        }

        cout << left << setw(5) << (i + 1)
            << setw(20) << (p.name.empty() ? "-" : p.name)
            << setw(15) << (p.contact.empty() ? "-" : p.contact)
            << setw(25) << meals
            << setw(20) << allergies << endl;
    }
    cout << "\n[0] Cancel" << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;

    cout << "Select participant number to edit (0 to cancel): ";
    cin >> choice;
    cin.ignore();

    if (!checkDigit(choice) || stoi(choice) < 0 || stoi(choice) > r.participants.size()) {
        cout << "Invalid choice.\n";
        pause();
        return;
    }
    else if (stoi(choice) == 0) return;

    pIndex = stoi(choice) - 1;
    Participant temp = r.participants[pIndex];

    while (true) {
        clearScreen();
        Participant& selected = temp;
        cout << "Editing Guest #" << pIndex + 1 << endl;
        cout << "---------------------------------------------" << endl;
        cout << "1. Name: " << (selected.name.empty() ? "-" : selected.name) << endl;
        cout << "2. Contact: " << (selected.contact.empty() ? "-" : selected.contact) << endl;
        cout << "3. Meal/Allergy: ";
        if (selected.meal.empty()) cout << "-";
        else {
            for (int j = 0; j < selected.meal.size(); j++) {
                if (j != 0) cout << "/";
                cout << selected.meal[j];
            }
        }
        cout << "\n\n[0] Finish editing\n";
        cout << "---------------------------------------------" << endl;
        cout << "Enter the number of the field to edit (Eg. 1 or 1,3): ";

        string fieldInput;
        getline(cin, fieldInput);

        if (fieldInput == "0") break; // Finish editing

        stringstream ss(fieldInput);
        string token;
        while (getline(ss, token, ',')) {
            if (!checkDigit(token)) continue;
            int field = stoi(token);
            switch (field) {
            case 1: {
                cout << "Enter new name (leave blank to keep \"" << (selected.name.empty() ? "-" : selected.name) << "\"): ";
                string newName;
                getline(cin, newName);
                if (!newName.empty()) selected.name = newName;
                break;
            }
            case 2: {
                cout << "Enter new contact (leave blank to keep \"" << (selected.contact.empty() ? "-" : selected.contact) << "\"): ";
                string newContact;
                getline(cin, newContact);
                if (!newContact.empty()) {
                    while (!checkPhone(newContact)) {
                        validFormat();
                        cout << "Please enter a valid contact number (Eg. 012-345 6789): ";
                        getline(cin, newContact);
                        if (newContact.empty()) break;
                    }
                    if (!newContact.empty()) selected.contact = newContact;
                }
                break;
            }
            case 3:
                selected.meal.clear();
                selected.allergyDetails.clear();
                inputMealAndAllergy(selected);
                break;
            default:
                cout << "Invalid choice, try again.\n";
                pause();
                break;
            }
        }
    }

    clearScreen();
    cout << "------------Summary of Guest #" << pIndex + 1 << "---------" << endl;
    cout << "Name: " << (temp.name.empty() ? "-" : temp.name) << endl;
    cout << "Contact: " << (temp.contact.empty() ? "-" : temp.contact) << endl;
    cout << "Meals: ";
    if (temp.meal.empty()) cout << "-";
    else {
        for (int j = 0; j < temp.meal.size(); j++) {
            if (j != 0) cout << ", ";
            cout << temp.meal[j];
        }
    }
    cout << "\nAllergies: ";
    if (temp.allergyDetails.empty()) cout << "-";
    else {
        bool first = true;
        for (auto& a : temp.allergyDetails) {
            if (!first) cout << ", ";
            cout << a;
            first = false;
        }
    }
    cout << endl;
    cout << "------------------------------------------------" << endl;
    while (true) {
        cout << "Confirm changes? (Y/N): ";
        char confirmEdit;
        cin >> confirmEdit;
        cin.ignore();
        if (confirmEdit == 'Y' || confirmEdit == 'y') {
            r.participants[pIndex] = temp;
            cout << "Participant updated successfully.\n";
            pause();
            break;
        }
        else if (confirmEdit == 'N' || confirmEdit == 'n') {
            cout << "Changes discarded.\n";
            pause();
            break;
        }
        else {
            cout << "Invalid input. Please enter 'Y' or 'N'.\n";
            pause();
        }
    }
}

void showParticipants(const vector<Registration>& regs, const vector<EventSchedule>& events, const string& loggedInuserID, const string& msg) {
    vector<EventSchedule> filteredEvents = getFilterEvent(events, loggedInuserID);
    if (filteredEvents.empty()) { 
        cout << "No events available.\n"; 
        pause(); 
        return; 
    }

    displayEventsTable(filteredEvents, regs);
    int index = findCreatedEventByID(filteredEvents, msg);
    if (index == -1) return;
    clearScreen();
    showEventDetails(filteredEvents[index], {}, {}, regs, true);

    for (const auto& r : regs) {
        //found
        if (r.eventID == filteredEvents[index].eventId) {
            clearScreen();
            cout << "------------------------------------------------------------------------------------------" << endl;
            cout << "Registered Participants for Event [ID: " << filteredEvents[index].eventId << "]" << endl;
            cout << "------------------------------------------------------------------------------------------" << endl;
            cout << left << setw(5) << "No"
                << setw(20) << "Name"
                << setw(15) << "Contact"
                << setw(25) << "Meals"
                << setw(20) << "Allergies" << endl;
            cout << "------------------------------------------------------------------------------------------" << endl;

            for (int i = 0; i < r.participants.size(); i++) {
                const Participant& p = r.participants[i];

                string meals = p.meal.empty() ? "-" : "";
                for (int j = 0; j < p.meal.size(); j++) {
                    if (j != 0) meals += "/";
                    meals += p.meal[j];
                }

                string allergies = p.allergyDetails.empty() ? "-" : "";
                bool first = true;
                for (auto& a : p.allergyDetails) {
                    if (!first) allergies += ",";
                    allergies += a;
                    first = false;
                }

                cout << left << setw(5) << (i + 1)
                    << setw(20) << (p.name.empty() ? "-" : p.name)
                    << setw(15) << (p.contact.empty() ? "-" : p.contact)
                    << setw(25) << meals
                    << setw(20) << allergies << endl;
            }
            cout << "------------------------------------------------------------------------------------------" << endl;
            pause();
            return;
        }
    }

    cout << "No participants registered for this event.\n";
    pause();
}

string trimQuotes(const string& str) {
    if (str.empty()) return str;
    size_t start = str.find_first_not_of("\"");
    if (start == string::npos) return str;  // All quotes?
    size_t end = str.find_last_not_of("\"");
    return str.substr(start, end - start + 1);
}

void addRegistration(vector<Registration>& regs, const vector<EventSchedule>& events, const vector<Issue>& issues, const vector<Feedback>& feedbacks, const vector<Venue>& venueList, const string& loggedInuserID) {
    vector<EventSchedule> filteredEvents = getFilterEvent(events, loggedInuserID);

    vector<EventSchedule> registrationEligibleEvents;
    for (const auto& e : filteredEvents) {
        if (e.eventStatus == "Pending" || e.eventStatus == "Ongoing") {
            registrationEligibleEvents.push_back(e);
        }
    }

    if (filteredEvents.empty()) {
        cout << "No events available to register.\n";
        pause();
        return;
    }

    vector<string> warnings;
    for (auto& ev : registrationEligibleEvents) {
        string eventVenueName = trimQuotes(ev.selectedVenue.name);
        bool matched = false;
        for (const auto& v : venueList) {
            if (v.name == eventVenueName) {
                ev.selectedVenue = v;
                matched = true;
                break;
            }
        }
        if (!matched) {
            warnings.push_back("Warning: No venue match for event '" + ev.eventId + "' venue '" + ev.selectedVenue.name + "' (trimmed: '" + eventVenueName + "')\n");
        }
    }
    if (!warnings.empty()) {
        for (const auto& warning : warnings) {
            cout << warning;
        }
        pause();
    }


    for (auto& ev : filteredEvents) {
        string eventVenueName = trimQuotes(ev.selectedVenue.name);
        bool matched = false;
        for (const auto& v : venueList) {
            if (v.name == eventVenueName) {
                ev.selectedVenue = v;
                matched = true;
                break;
            }
        }
        if (!matched) {
            cout << "Warning: No venue match for event '" << ev.eventId << "' venue '" << ev.selectedVenue.name << "' (trimmed: '" << eventVenueName << "')\n";
        }
    }

    displayEventsTable(registrationEligibleEvents, regs);
    int index = findEventByIDWithStatuses(registrationEligibleEvents, "Enter Event ID to register (only 'Pending' or 'Ongoing' events, 0 to cancel): ", { "Pending", "Ongoing" });
    if (index == -1) {
        cout << "Returning back...\n";
        pause();
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    showEventDetails(registrationEligibleEvents[index], {}, {}, regs, true);

    Registration* regPtr = nullptr;
    for (auto& r : regs) {
        if (r.eventID == registrationEligibleEvents[index].eventId) {
            regPtr = &r;
            break;
        }
    }

    if (!regPtr) {
        regs.push_back(Registration{});
        regPtr = &regs.back();
        regPtr->eventID = registrationEligibleEvents[index].eventId;
        regPtr->userID = registrationEligibleEvents[index].host.userID;
    }

    Registration& reg = *regPtr;
    cout << "Venue capacity: " << registrationEligibleEvents[index].selectedVenue.capacity << endl;
    cout << "Current participants: " << reg.participants.size() << endl;
    int seatsLeft = registrationEligibleEvents[index].selectedVenue.capacity - reg.participants.size();
    cout << "Seats left: " << seatsLeft << endl;
    if (seatsLeft <= 0) {
        cout << "Event is full. Cannot register more participants.\n";
        pause();
        return;
    }
    cout << "--------------------------------------------------------------------------" << endl;
    int pax;
    string input;
    while (true) {
        cout << "Enter number of guests to register (max " << seatsLeft << "): ";
        cin >> input;
        if (checkDigit(input) && stoi(input) > 0 && stoi(input) <= seatsLeft) {
            pax = stoi(input);
            break;
        }
        else {
            errorMessageNumber();
        }
    }
    cin.ignore();

    char choice;    
    while (true) {
        cout << "Do you want to enter guest details now? (Y/N): ";
        cin >> choice;
        cin.ignore();
        if (choice == 'Y' || choice == 'y' || choice == 'N' || choice == 'n') break;
        cout << "Invalid input. Please enter 'Y' or 'N'.\n";
    }

    if (choice == 'Y' || choice == 'y') {
        for (int i = 0; i < pax; i++) {
            Participant p;
            p.isAttend = false;

            while (true) {
                clearScreen();
                showEventDetails(registrationEligibleEvents[index], {}, {}, regs, false);

                cout << "------------------------------------------------------------------------------------------\n";
                cout << "Registered Participants for Event [" << registrationEligibleEvents[index].eventId << "]\n";
                cout << "------------------------------------------------------------------------------------------\n";
                cout << left << setw(5) << "No" << setw(20) << "Name"
                    << setw(15) << "Contact" << setw(25) << "Meals" << setw(20) << "Allergies" << endl;
                cout << "------------------------------------------------------------------------------------------\n";

                for (int j = 0; j < reg.participants.size(); j++) {
                    const Participant& temp = reg.participants[j];

                    string meals = temp.meal.empty() ? "-" : "";
                    for (int k = 0; k < temp.meal.size(); k++) {
                        if (k != 0) meals += "/";
                        meals += temp.meal[k];
                    }

                    string allergies = temp.allergyDetails.empty() ? "-" : "";
                    bool first = true;
                    for (auto& a : temp.allergyDetails) {
                        if (!first) allergies += ",";
                        allergies += a;
                        first = false;
                    }

                    cout << left << setw(5) << (j + 1)
                        << setw(20) << (temp.name.empty() ? "-" : temp.name)
                        << setw(15) << (temp.contact.empty() ? "-" : temp.contact)
                        << setw(25) << meals
                        << setw(20) << allergies << endl;
                }
                cout << "------------------------------------------------------------------------------------------\n";

                cout << "Enter Name (leave blank to skip): ";
                getline(cin, p.name);

                cout << "Enter Contact (leave blank to skip): ";
                getline(cin, p.contact);
                if (!p.contact.empty()) {
                    while (!checkPhone(p.contact)) {
                        validFormat();
                        cout << "Please enter a valid contact number (Eg. 012-3456789): ";
                        getline(cin, p.contact);
                        if (p.contact.empty()) break;
                    }
                }

                inputMealAndAllergy(p);

                char confirmGuest;
                cout << "\nConfirm this guest? (Y/N): ";
                cin >> confirmGuest;
                cin.ignore();
                if (confirmGuest == 'Y' || confirmGuest == 'y') {
                    reg.participants.push_back(p);
                    break;
                }
                else if (confirmGuest == 'N' || confirmGuest == 'n') {
                    cout << "Participant details discarded.\n";
                    pause();
                    break;
                }
                else {
                    cout << "Invalid input. Please enter 'Y' or 'N'.\n";
                    pause();
                }
            }

            seatsLeft = registrationEligibleEvents[index].selectedVenue.capacity - reg.participants.size();
            if (seatsLeft <= 0) {
                cout << "Event has reached maximum capacity.\n";
                break;
            }
        }
    }
    else {
        cout << "You are reserving " << pax << " spot(s) without details for Event [" << registrationEligibleEvents[index].eventId << "]. Confirm? (Y/N): ";
        char confirm;
        cin >> confirm;
        cin.ignore();
        if (confirm == 'Y' || confirm == 'y') {
            for (int i = 0; i < pax; i++) {
                Participant p;
                p.isAttend = false;
                reg.participants.push_back(p);
            }
            cout << pax << " spot(s) reserved for Event [" << registrationEligibleEvents[index].eventId << "]. You can add participant details later.\n";
        }
        else {
            cout << "Reservation cancelled.\n";
            pause();
            return;
        }
    }

    reg.pax = reg.participants.size();
    cout << "------------------------------------------------------------------------------------------\n";
    cout << "Registered Participants for Event [" << registrationEligibleEvents[index].eventId << "]\n";
    cout << "------------------------------------------------------------------------------------------\n";
    cout << left << setw(5) << "No" << setw(20) << "Name"
        << setw(15) << "Contact" << setw(25) << "Meals" << setw(20) << "Allergies" << endl;
    cout << "------------------------------------------------------------------------------------------\n";

    for (int j = 0; j < reg.participants.size(); j++) {
        const Participant& temp = reg.participants[j];

        string meals = temp.meal.empty() ? "-" : "";
        for (int k = 0; k < temp.meal.size(); k++) {
            if (k != 0) meals += "/";
            meals += temp.meal[k];
        }

        string allergies = temp.allergyDetails.empty() ? "-" : "";
        bool first = true;
        for (auto& a : temp.allergyDetails) {
            if (!first) allergies += ",";
            allergies += a;
            first = false;
        }

        cout << left << setw(5) << (j + 1)
            << setw(20) << (temp.name.empty() ? "-" : temp.name)
            << setw(15) << (temp.contact.empty() ? "-" : temp.contact)
            << setw(25) << meals
            << setw(20) << allergies << endl;
    }
    cout << "------------------------------------------------------------------------------------------\n";
    cout << "\nRegistration updated successfully for Event: " << reg.eventID << endl;
    pause();
}

// ---------- Menus ---------- 

void mainRegistrationMenu(vector<Registration>& regs, vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedbacks, vector<Venue>& venues, const string& loggedInuserID, UserRole role) {
    string choice;
    do {
        readCreatedEventFile("events.txt", events);
        readIssuesFromFile("issues.txt", issues);
        readFeedbacksFromFile("feedbacks.txt", feedbacks);
        readRegistrationFile("registrations.txt", regs);
        clearScreen();
        cout << "=====================================\n";
        cout << "     PARTICIPANT REGISTRATION MENU \n";
        cout << "=====================================\n";

        if (role == HOST) {
            cout << "[1] Add participant(s)\n";
            cout << "[2] Edit my participant(s)\n";
            cout << "[3] Delete my participant(s)\n";
            cout << "[4] Show my participant(s)\n";
        }
        else if (role == STAFF) {
            cout << "[1] Add participant(s)\n";
            cout << "[2] Edit participant(s)\n";
            cout << "[3] Delete participant(s)\n";
            cout << "[4] Show participant(s)\n";
        }

        cout << "[0] Exit\n" << endl;
        cout << "Choose an option: ";
        cin >> choice;

        if (!checkDigit(choice) || stoi(choice) < 0 || stoi(choice) > 4) {
            errorMessageNumber();
            pause();
            continue;
        }

        int c = stoi(choice);
        switch (c) {
        case 1:
            clearScreen();
            if (role == HOST) {
                addRegistration(regs, events, issues, feedbacks, venues, loggedInuserID);
            }
            else if (role == STAFF) {
                addRegistration(regs, events, issues, feedbacks,venues, loggedInuserID);
            }
            writeRegistrationFile("registrations.txt", regs);
            break;

        case 2:
            clearScreen();
            editParticipant(regs, events, loggedInuserID);
            writeRegistrationFile("registrations.txt", regs);
            break;

        case 3:
            clearScreen();
            deleteParticipant(regs, events, loggedInuserID);
            writeRegistrationFile("registrations.txt", regs);
            break;

        case 4:
            clearScreen();
            showParticipants(regs, events, loggedInuserID, "Enter Event ID to view participants (0 to cancel): ");
            break;

        case 0:
            return;
        }
    } while (choice != "0");
}
