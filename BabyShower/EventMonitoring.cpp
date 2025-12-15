#include "EventMonitoring.h"
#include "EventRegistration.h"
#include "DataStructure.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <fstream>
using namespace std;

// ---------- Helper Functions ----------

string getEventStatusString(int n) {
    string status[] = { "Pending", "Ongoing", "Completed", "Cancelled" };
    if (n >= 1 && n <= 4)
    {
        return status[n - 1];
    }

    return "Unknown";
}

int getEventIndexByID(const vector<EventSchedule>& events, const string& input) {
    for (int i = 0; i < events.size(); i++) {
        if (events[i].eventId == input) return i;
    }
    return -1;
}

int findEventByIDWithStatuses(const vector<EventSchedule>& events, string msg, const vector<string>& allowedStatuses) {
    string input;
    int index = -1;

    do {
        cout << msg;
        cin >> input;
        if (input == "0") return -1;

        index = getEventIndexByID(events, input);
        if (index != -1) {
            for (auto& status : allowedStatuses) {
                if (events[index].eventStatus == status) {
                    return index;
                }
            }
            cout << "Event found, but it must be ";
            for (int j = 0; j < allowedStatuses.size(); j++) {
                cout << "'" << allowedStatuses[j] << "'";
                if (j < allowedStatuses.size() - 1) cout << " or ";
            }
            cout << " to proceed.\n";
        }
        else {
            cout << "Invalid Event ID. Try again or enter 0 to cancel.\n";
        }
    } while (true);
}

// ---------- Generate ID ----------
string generateNextID(const vector<Issue>& issues, const vector<Feedback>& feedbacks, char type) {
    int maxID = 0;

    if (type == 'I') {
        for (const auto& i : issues) {
            int num = stoi(i.issueID.substr(1)); // remove 'I'
            if (num > maxID) {
                maxID = num;
            }
        }
    }
    else if (type == 'F') {
        for (const auto& f : feedbacks) {
            int num = stoi(f.feedbackID.substr(1)); // remove 'F'
            if (num > maxID) {
                maxID = num;
            }
        }
    }

    stringstream ss;
    ss << type << setw(3) << setfill('0') << (maxID + 1);
    return ss.str();
}

// ---------- Read file ----------
void readCreatedEventFile(const string& filename, vector<EventSchedule>& events) {
    ifstream infile(filename);

    if (!infile.is_open()) {
        cout << "Error opening file: " << filename << endl;
        return;
    }
    events.clear();
    string line;
    
    while (getline(infile, line)) {
        if (line.empty())continue;

        vector<string> fields = split(line, '|');
        if (fields.size() != 10) {
            cout << "Warning: Skipping malformed line in file: " << line << endl;
            continue;
        }

        EventSchedule e;

        e.eventId = fields[0];
        e.eventName = fields[1];
        e.host.userID = fields[2];
        e.host.hostName = fields[3];
        e.host.hostContact = fields[4];
        e.date = fields[5];
        e.startTime = fields[6];
        e.endTime = fields[7];
        e.selectedVenue.name = fields[8];
        e.eventStatus = fields[9];


        events.push_back(e);
    }
    infile.close();
}

void readIssuesFromFile(const string& filename, vector<Issue>& issues) {
    ifstream inFile(filename);
    if (!inFile) return;
    issues.clear();
    string line;
    while (getline(inFile, line)) {
        stringstream ss(line);
        Issue i;
        getline(ss, i.issueID, '|');
        getline(ss, i.eventID, '|');
        getline(ss, i.reportedBy, '|');
        getline(ss, i.description, '|');

        // trim quotes
        if (!i.reportedBy.empty() && i.reportedBy.front() == '"' && i.reportedBy.back() == '"') {
            i.reportedBy = i.reportedBy.substr(1, i.reportedBy.size() - 2);
        }

        issues.push_back(i);
    }
}

void readFeedbacksFromFile(const string& filename, vector<Feedback>& feedbacks) {
    ifstream in(filename);
    if (!in) { cerr << "Error opening file!\n"; return; }
    feedbacks.clear();
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Feedback f;
        getline(ss, f.feedbackID, '|');
        getline(ss, f.eventID, '|');
        getline(ss, f.contact, '|');
        getline(ss, f.comments, '|');
        feedbacks.push_back(f);
    }
    in.close();
}

void readHostFromFile(const string& filename, vector<Host>& hosts){
    hosts.clear();
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening host file: " << filename << endl;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<string> fields;
        string field;
        stringstream ss(line);
        while (getline(ss, field, '|')) {
            fields.push_back(field);
        }

        if (fields.size() < 3) {
            cout << "Warning: Skipping malformed host line: " << line << endl;
            continue;
        }

        Host h;
        h.userID = fields[0];
        h.hostName = fields[1];
        h.hostContact = fields[2];
        // Handle username field - if it exists, use it; otherwise, set empty
        h.username = (fields.size() > 3) ? fields[3] : "";
        hosts.push_back(h);
    }

    file.close();
}

void readAttendanceFromFile(const string& filename, vector<Registration>& regs) {
    ifstream infile(filename);
    if (!infile) {
        cout << "Failed to open file!\n";
        return;
    }
    //EventID | P1;Present| P2;Absent
    string line;
    while (getline(infile, line)) {
        stringstream ss(line);
        string eventID;
        getline(ss, eventID, '|'); 

        Registration* regPtr = nullptr;
        for (auto& r : regs) {
            if (r.eventID == eventID) {
                regPtr = &r;
                break;
            }
        }
        if (!regPtr) continue;

        Registration& r = *regPtr;
        string token;
        int participant = 0;

        while (getline(ss, token, '|') && participant < r.participants.size()) {
            stringstream part(token);
            string name, atd;
            getline(part, name, ';');
            getline(part, atd, ';');

            if (atd == "Present") {
                r.participants[participant].isAttend = true;
            }
            else {
                r.participants[participant].isAttend = false;
            }
            participant++;
        }
    }
    infile.close();
}

// ---------- Write file ----------
void writeCreatedEventFile(const string& filename, const vector<EventSchedule> events) {
    ofstream outfile(filename, ios::trunc); // overwrite file = erase + write

    if (!outfile.is_open()) {
        cout << "Error opening file for writing: " << filename << endl;
        return;
    }
    for (const auto& e : events) {
        outfile << e.eventId << "|"
            << e.eventName << "|"
            << e.host.userID << "|"     
            << e.host.hostName << "|"
            << e.host.hostContact << "|"
            << e.date << "|"
            << e.startTime << "|"
            << e.endTime << "|"
            << e.selectedVenue.name << "|"
            << e.eventStatus << "\n";


    }
    outfile.close();
}

void writeIssuesToFile(const string& filename,const vector<Issue>& issues) {
    ofstream out(filename);
    if (!out) { cerr << "Error opening file!\n"; return; }
    for (const auto& i : issues) {
        out << i.issueID << "|"
            << i.eventID << "|"
            << i.reportedBy << "|"
            << i.description << "\n";
    }
    out.close();
}

void writeFeedbacksToFile(const string& filename, const vector<Feedback>& feedbacks) {
    ofstream out(filename);
    if (!out) { cerr << "Error opening file!\n"; return; }
    for (const auto& f : feedbacks) {
        out << f.feedbackID << "|"
            << f.eventID << "|"
            << f.contact << "|"
            << f.comments << "\n";
    }
    out.close();
}

void writeAttendanceToFile(const string& filename, const vector<Registration>& regs) {
    ofstream out(filename, ios::trunc);
    if (!out) {
        cout << "Failed to open file!\n";
        return;
    }

    for (const auto& r : regs) {
        bool hasValidParticipants = false;
        for (const auto& p : r.participants) {
            if (!p.name.empty() || !p.contact.empty()) {
                hasValidParticipants = true;
                break;
            }
        }
        if (!hasValidParticipants) continue;

        out << r.eventID;
        for (const auto& p : r.participants) {
            if (!p.name.empty() || !p.contact.empty()) {
                out << "|" << (p.name.empty() ? "-" : p.name) << ";" << (p.isAttend ? "Present" : "Absent");
            }
        }
        out << endl;
    }

    out.close();
    cout << "Attendance saved to file.\n";
}
// ---------- Monitoring Functions ----------

void displayEventsTable(const vector<EventSchedule>& events, const vector<Registration>& regs) {
    clearScreen();
    cout << "========================================================================================================================================" << endl;
    cout << "                                         EVENTS & REGISTRATIONS                                                          " << endl;
    cout << "========================================================================================================================================" << endl;

    cout << left << setw(5) << "No"
        << setw(12) << "Event ID"
        << setw(35) << "Event Name"
        << setw(35) << "Venue"  
        << setw(12) << "Date"
        << setw(10) << "Start"
        << setw(10) << "End"
        << setw(13) << "Status"
        << setw(5) << "Pax" << endl;

    cout << "----------------------------------------------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < events.size(); i++) {
        const EventSchedule& e = events[i];

        int pax = 0;
        for (const auto& r : regs) {
            if (r.eventID == e.eventId) {
                pax += r.participants.size();  // sum participants
            }
        }

        cout << left << setw(5) << (i + 1)
            << setw(12) << e.eventId
            << setw(35) << e.eventName
            << setw(35) << e.selectedVenue.name
            << setw(12) << e.date
            << setw(10) << e.startTime
            << setw(10) << e.endTime
            << setw(13) << e.eventStatus
            << setw(5) << pax << endl;
    }

    cout << "========================================================================================================================================" << endl;
}

void displayEventSummaryDetails(const EventSchedule& after, int i, const EventSchedule* before, const vector<Issue>& issues, const vector<Feedback>& feedbacks) {
    clearScreen();
    cout << "================================================================================" << endl;
    if (before) {
        cout << "                           UPDATED EVENT #" << i + 1 << " DETAILS [ID: " << after.eventId << "]" << endl;
    }
    else {
        cout << "                         CONFIRM EVENT #" << i + 1 << " DETAILS [ID: " << after.eventId << "]" << endl;
    }
    cout << "================================================================================" << endl;

    // Lambda to print each field in table-like format
    auto printField = [&](const string& label, const string& afterValue, const string& beforeValue) {
        cout << left << setw(20) << label << ": " << setw(30) << afterValue;
        if (before && afterValue != beforeValue) {
            cout << " [UPDATED]";
        }
        cout << endl;
        };

    printField("Event Name", after.eventName, before ? before->eventName : after.eventName);
    printField("Host Name", after.host.hostName, before ? before->host.hostName : after.host.hostName);
    printField("Host Contact", after.host.hostContact, before ? before->host.hostContact : after.host.hostContact);
    printField("Date", after.date, before ? before->date : after.date);
    printField("Status", after.eventStatus, before ? before->eventStatus : after.eventStatus);
    printField("Start Time", after.startTime, before ? before->startTime : after.startTime);
    printField("End Time", after.endTime, before ? before->endTime : after.endTime);
    printField("Venue", after.selectedVenue.name, before ? before->selectedVenue.name : after.selectedVenue.name);

    if (after.eventStatus == "Completed") {
        int iCount = 0, fCount = 0;
        for (const auto& issue : issues) {
            if (issue.eventID == after.eventId) iCount++;
        }
        for (const auto& f : feedbacks) {
            if (f.eventID == after.eventId) fCount++;
        }
        printField("Total Issues", to_string(iCount), to_string(iCount));
        printField("Total Feedbacks", to_string(fCount), to_string(fCount));
    }

    cout << "================================================================================" << endl;
}

int selectEventStatus() {
    string input;
    do {
        cout << "------------------------------------------------------------" << endl;
        cout << "|                   Select Event Status                    |" << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << "[1] Pending" << endl;
        cout << "[2] Ongoing" << endl;
        cout << "[3] Completed" << endl;
        cout << "[4] Cancelled" << endl;
        cout << "[0] Back" << endl;
        cout << "Choose status to view : ";
        cin >> input;

        if (!checkDigit(input) || stoi(input) < 0 || stoi(input) > 4) {
            errorMessageNumber();
            pause();
            continue;
        }
        if (stoi(input) == 0) {
            return 0;
        }

        return stoi(input);

    } while (true);
}

void viewStatusEvent(const vector<EventSchedule>& events,
    const vector<Issue>& issues,
    const vector<Feedback>& feedbacks,
    const vector<Registration>& regs) {

    int statusInd = selectEventStatus();
    string statusStr = getEventStatusString(statusInd);
    bool found = false;

    // Header
    clearScreen();
    cout << "======================================================================================================================================================" << endl;
    cout << "                                                        Viewing '" << statusStr << "' Events                                               " << endl;
    cout << "======================================================================================================================================================" << endl;

    cout << left << setw(5) << "No"
        << setw(10) << "Event ID"
        << setw(35) << "Event Name"
        << setw(12) << "Date"
        << setw(10) << "Start"
        << setw(10) << "End"
        << setw(35) << "Venue"
        << setw(13) << "Status"
        << setw(5) << "Pax"
        << setw(7) << "Issues"
        << setw(9) << "Feedback" << endl;

    cout << "-----------------------------------------------------------------------------------------------------------------------------------------------------" << endl;

    // Display only events matching the selected status
    int count = 0;
    for (int i = 0; i < events.size(); i++) {
        if (events[i].eventStatus == statusStr) {
            const EventSchedule& e = events[i];

            int pax = 0;
            for (const auto& r : regs) {
                if (r.eventID == e.eventId) {
                    pax = r.participants.size();
                    break;
                }
            }

            int issueCount = 0;
            for (const auto& iss : issues) {
                if (iss.eventID == e.eventId) issueCount++;
            }

            int feedbackCount = 0;
            for (const auto& fb : feedbacks) {
                if (fb.eventID == e.eventId) feedbackCount++;
            }

            cout << left << setw(5) << (++count)
                << setw(10) << e.eventId
                << setw(35) << e.eventName
                << setw(12) << e.date
                << setw(10) << e.startTime
                << setw(10) << e.endTime
                << setw(35) << e.selectedVenue.name
                << setw(13) << e.eventStatus
                << setw(5) << pax
                << setw(7) << issueCount
                << setw(9) << feedbackCount << endl;

            found = true;
        }
    }

    if (!found) cout << "No events found with status '" << statusStr << "'." << endl;

    cout << "======================================================================================================================================================" << endl;
    pause();
}

// ---------- Show Event Details ----------
void showEventDetails(const EventSchedule& e, const vector<Issue>& issues, const vector<Feedback>& feedbacks, const vector<Registration>& regs, bool clear = false) {
    if (clear) clearScreen();

    cout << "============================================================\n";
    cout << " Event Details [ID: " << e.eventId << "]\n";
    cout << "============================================================\n";

    int paxCount = 0;
    for (const auto& r : regs) {
        if (r.eventID == e.eventId) {
            paxCount = r.participants.size();
            break;
        }
    }

    cout << left << setw(15) << "Event Name:" << e.eventName << endl;
    cout << left << setw(15) << "Host Name:" << e.host.hostName << endl;
    cout << left << setw(15) << "Contact:" << e.host.hostContact << endl;
    cout << left << setw(15) << "Date:" << e.date << endl;
    cout << left << setw(15) << "Time:" << e.startTime << " - " << e.endTime << endl;
    cout << left << setw(15) << "Venue:" << e.selectedVenue.venueID << endl;
    cout << left << setw(15) << "Status:" << e.eventStatus << endl;
    cout << left << setw(15) << "Registered:" << paxCount << " participant(s)\n";

    if (e.eventStatus == "Completed") {
        int iCount = 0, fCount = 0;
        for (const auto& i : issues) { 
            if (i.eventID == e.eventId) { 
                iCount++; 
            }
        }
        for (const auto& f : feedbacks) {
            if (f.eventID == e.eventId) {
                fCount++;
            }
        }
        cout << left << setw(15) << "Issues:" << iCount << endl;
        cout << left << setw(15) << "Feedbacks:" << fCount << endl;
    }

    cout << "============================================================\n";
}


void quickUpdateEventStatus(vector<EventSchedule>& events, const vector<Issue>& issues, const vector<Feedback>& feedbacks, const vector<Registration>& regs) {
    while (true) {
        clearScreen();

        // Display all events in table format
        cout << "=====================================================================================================================================" << endl;
        cout << "                                                  QUICK EVENT STATUS UPDATE                                                   " << endl;
        cout << "=====================================================================================================================================" << endl;

        cout << left << setw(5) << "No"
            << setw(10) << "Event ID"
            << setw(35) << "Event Name"
            << setw(12) << "Date"
            << setw(10) << "Start"
            << setw(10) << "End"
            << setw(35) << "Venue"
            << setw(13) << "Status"
            << setw(5) << "Pax" << endl;

        cout << "-------------------------------------------------------------------------------------------------------------------------------------" << endl;

        for (int i = 0; i < events.size(); i++) {
            const EventSchedule& e = events[i];
            int pax = 0;
            for (const auto& r : regs) {
                if (r.eventID == e.eventId) {
                    pax = r.participants.size();
                    break;
                }
            }
            cout << left << setw(5) << (i + 1)
                << setw(10) << e.eventId
                << setw(35) << e.eventName
                << setw(12) << e.date
                << setw(10) << e.startTime
                << setw(10) << e.endTime
                << setw(35) << e.selectedVenue.name
                << setw(13) << e.eventStatus
                << setw(5) << pax << endl;
        }

        cout << "=====================================================================================================================================" << endl;

        int index = findCreatedEventByID(events, "Enter Event ID to update status (0 to cancel): ");
        if (index == -1) {
            cout << "\nReturning back to 'Event Monitoring Menu'...";
            pause();
            return;
        }

        // Display summary details of selected event
        displayEventSummaryDetails(events[index], index, nullptr, issues, feedbacks);

        int select = selectEventStatus();
        if (select == 0) continue;

        EventSchedule before = events[index];
        events[index].eventStatus = getEventStatusString(select);

        displayEventSummaryDetails(events[index], index, &before, issues, feedbacks);

        cout << "------------------------------------------------" << endl;
        char confirm;
        while (true) {
            cout << "Confirm update? (Y/N): ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y') {
                cout << "\nEvent status updated successfully.\n";
                cout << "Returning back..." << endl;
                pause();
                return;
            }
            else if (confirm == 'N' || confirm == 'n') {
                events[index] = before; 
                cout << "\nNo changes saved.\n";
                cout << "Do you want to continue updating other events? (Y/N): ";
                char confirm2;
                cin >> confirm2;

                if (confirm2 == 'Y' || confirm2 == 'y') {
                    break; 
                }
                else if (confirm2 == 'N' || confirm2 == 'n') {
                    cout << "Returning back..." << endl;
                    pause();
                    return;
                }
                pause();
            }
        }
    }
}


void editIssue(vector<Issue>& issues, const vector<EventSchedule>& events) {
    if (issues.empty()) {
        cout << "No issues to edit.\n";
        pause();
        return;
    }

    while (true) {
        clearScreen();
        cout << "============================================================\n";
        cout << "|                        Edit Issues                       |\n";
        cout << "============================================================\n";
         
        for (const auto& i : issues) {
            const EventSchedule* e = nullptr;
            for (const auto& event : events) {
                if (event.eventId == i.eventID) { e = &event; break; }
            }
            cout << "[" << i.issueID << "] Event: " << (e ? e->eventName : i.eventID) << " -> " << i.description << "\n";
        }
        cout << "------------------------------------------------" << endl;
        string issueID;
        cout << "Enter Issue ID to edit (0 to cancel): ";
        cin >> issueID;
        cin.ignore();

        if (issueID == "0") {
            cout << "Returning back...\n";
            pause();
            return;
        }

        Issue* selectedIssue = nullptr;
        for (auto& i : issues) {
            if (i.issueID == issueID) {
                selectedIssue = &i;
                break;
            }
        }

        if (!selectedIssue) {
            cout << "Invalid Issue ID.\n";
            pause();
            continue;
        }

        cout << "Current description: " << selectedIssue->description << endl;
        string newDesc;
        cout << "Enter new description: ";
        getline(cin, newDesc);
        
        cout << "\n------------------ Update of issue --------------------" << endl;


        if (!newDesc.empty()) {
            char confirm;
            cout << "Confirm to update issue's description to '" << newDesc << "'? (Y / N) : ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y') {
                selectedIssue->description = newDesc;
                cout << "Issue updated successfully.\n";
                cout << "Returning back...";
                pause();
                return;
            }
            else if (confirm == 'N' || confirm == 'n') {
                char confirm2;
                cout << "Changes cancelled" << endl;
                cout << "Do you want to continue edit others issue? (Y/N): ";
                cin >> confirm2;
                if (confirm2 == 'Y' || confirm2 == 'y') {
                    continue; 
                }
                else {
                    cout << "Returning back...";
                    pause();
                    return;
                }
            }
            else {
                cout << "Invalid input. Please enter Y or N.\n";
                pause();
            }

        }
        else {
            cout << "No changes made.\n";
            pause();
        }
    }
}

void editFeedback(vector<Feedback>& feedbacks, const vector<EventSchedule>& events) {
    if (feedbacks.empty()) {
        cout << "No feedback to edit.\n";
        pause();
        return;
    }

    while (true) {
        clearScreen();
        cout << "============================================================\n";
        cout << "|                      Edit Feedback                       |\n";
        cout << "============================================================\n";

        for (const auto& f : feedbacks) {
            const EventSchedule* e = nullptr;
            for (const auto& event : events) {
                if (event.eventId == f.eventID) { e = &event; break; }
            }
            cout << "[" << f.feedbackID << "] Event: " << (e ? e->eventName : f.eventID) << " -> " << f.comments << "\n";
        }
        cout << "------------------------------------------------" << endl;
        string feedbackID;
        cout << "Enter feedback ID to edit (0 to cancel): ";
        cin >> feedbackID;
        cin.ignore();

        if (feedbackID == "0") {
            cout << "Returning back...\n";
            pause();
            return;
        }

        Feedback* selectedFeedback = nullptr;
        for (auto& f : feedbacks) {
            if (f.feedbackID == feedbackID) {
                selectedFeedback = &f;
                break;
            }
        }

        if (!selectedFeedback) {
            cout << "Invalid Issue ID.\n";
            pause();
            continue;
        }

        cout << "Current feedback: " << selectedFeedback->comments << endl;
        string newFeedback;
        cout << "Enter new feedback: ";
        getline(cin, newFeedback);

        cout << "\n------------------ Update of feedback --------------------" << endl;

        if (!newFeedback.empty()) {
            char confirm;
            cout << "Confirm to update feedback to '" << newFeedback << "'? (Y / N) : ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y') {
                selectedFeedback->comments = newFeedback;
                cout << "Feedback updated successfully.\n";
                cout << "Returning back...";
                pause();
                return;
            }
            else if (confirm == 'N' || confirm == 'n') {
                cout << "Changes cancelled" << endl;
                char confirm2;
                cout << "Do you want to continue edit others feedback? (Y/N): ";
                cin >> confirm2;
                if (confirm2 == 'Y' || confirm2 == 'y') {
                    continue;
                }
                else {
                    cout << "\nReturning back...";
                    pause();
                    return;
                }
            }
            else {
                cout << "Invalid input. Please enter Y or N.\n";
                pause();
            }

        }
        else {
            cout << "No changes made.\n";
            pause();
        }
    }
}

void addIssue(vector<Issue>& issues, const vector<EventSchedule>& events, UserRole role) {
    while (true) {
        clearScreen();
        cout << "================================================================================\n";
        cout << "                            REPORT AN ISSUE                                      \n";
        cout << "================================================================================\n";

        cout << left << setw(10) << "EventID"
            << setw(40) << "Event Name"
            << setw(15) << "Status"
            << setw(10) << "Issues" << endl;
        cout << "--------------------------------------------------------------------------------\n";

        bool hasEvent = false;
        for (const auto& e : events) {
            if (e.eventStatus == "Ongoing" || e.eventStatus == "Completed") {
                int count = 0;
                for (const auto& i : issues) {
                    if (i.eventID == e.eventId) count++;
                }

                cout << left << setw(10) << e.eventId
                    << setw(40) << e.eventName
                    << setw(15) << e.eventStatus
                    << setw(10) << count << endl;

                hasEvent = true;
            }
        }

        if (!hasEvent) {
            cout << "No ongoing or completed events available.\n";
            pause();
            return;
        }

        cout << "\nRemarks: Issues can only be added for 'Ongoing' or 'Completed' events.\n";
        cout << "--------------------------------------------------------------------------------\n";

        int index = findEventByIDWithStatuses(events, "Enter Event ID to add issue (0 to cancel): ", { "Ongoing","Completed" });
        if (index == -1) {
            cout << "Returning back...\n";
            pause();
            return;
        }

        cin.ignore();
        string desc;
        cout << "Enter issue description for event '" << events[index].eventName << "': ";
        getline(cin, desc);

        if (!desc.empty()) {
            Issue newIssue;
            newIssue.issueID = generateNextID(issues, {}, 'I');
            newIssue.eventID = events[index].eventId;
            newIssue.reportedBy = (role == STAFF ? "STAFF" : "HOST");
            newIssue.description = desc;
            issues.push_back(newIssue);

            cout << "\nIssue [" << newIssue.issueID << "] recorded successfully.\n";
            pause();
            return;
        }
        else {
            cout << "No issue entered.\n";
            pause();
        }
    }
}

void addFeedback(vector<Feedback>& feedbacks, const vector<EventSchedule>& events, const string& userContact, UserRole role) {
    if (role != GUEST && role != HOST) {
        cout << "Only guests or hosts can provide feedback.\n";
        pause();
        return;
    }

    while (true) {
        clearScreen();
        cout << "================================================================================\n";
        cout << "|                          Share Your Feedback on the Event                    |\n";
        cout << "================================================================================\n";

        cout << left << setw(40) << "Event Name"
            << setw(25) << "Host Name"
            << setw(15) << "Status" << endl;
        cout << "--------------------------------------------------------------------------------\n";

        // Display completed events
        bool found = false;
        for (const auto& e : events) {
            if (e.eventStatus == "Completed") {
                cout << left << setw(40) << e.eventName
                    << setw(25) << e.host.hostName
                    << setw(15) << e.eventStatus << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "No completed events available.\n";
            pause();
            return;
        }

        cout << "--------------------------------------------------------------------------------\n";

        string hostInput;
        cout << "Enter Host Name to give feedback (0 to cancel): ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, hostInput);
        hostInput = trim(hostInput);

        if (hostInput == "0") return;

        // Find events by host name
        vector<int> matchedIndices;
        for (int i = 0; i < events.size(); i++) {
            if (events[i].eventStatus == "Completed" && events[i].host.hostName == hostInput) {
                matchedIndices.push_back(i);
            }
        }

        if (matchedIndices.empty()) {
            cout << "No completed event found for this host.\n";
            pause();
            continue;
        }

        // If multiple events found, let user choose
        int chosenIndex = matchedIndices[0];
        if (matchedIndices.size() > 1) {
            cout << "Multiple events found for this host:\n";
            for (int i = 0; i < matchedIndices.size(); i++) {
                int idx = matchedIndices[i];
                cout << "[" << i + 1 << "] " << events[idx].eventName
                    << " (" << events[idx].date << ", " << events[idx].eventStatus << ")\n";
            }
            cout << "Choose an event number: ";
            int selection;
            cin >> selection;
            if (selection < 1 || selection > matchedIndices.size()) {
                cout << "Invalid selection.\n";
                pause();
                continue;
            }
            chosenIndex = matchedIndices[selection - 1];
        }

        // Get feedback
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear newline
        string comment;
        cout << "Enter feedback for event '" << events[chosenIndex].eventName << "': ";
        getline(cin, comment);

        if (!comment.empty()) {
            Feedback newFeedback;
            newFeedback.feedbackID = generateNextID({}, feedbacks, 'F');
            newFeedback.eventID = events[chosenIndex].eventId;
            newFeedback.contact = trim(userContact);
            newFeedback.comments = comment;
            feedbacks.push_back(newFeedback);

            cout << "\nFeedback [" << newFeedback.feedbackID << "] recorded successfully.\n";
            return;
        }
        else {
            cout << "No feedback entered.\n";
            pause();
        }
    }
}

void showAllIssues(const vector<EventSchedule>& events, const vector<Issue>& issues, UserRole role, const string& userID) {
    clearScreen();
    cout << "=====================================================================================================================\n";
    cout << "                                             ALL REPORTED ISSUES                                 \n";
    cout << "=====================================================================================================================\n";

    cout << left << setw(10) << "IssueID"
        << setw(10) << "EventID"
        << setw(40) << "Event Name"
        << setw(20) << "Reported By"
        << setw(40) << "Description" << endl;
    cout << "---------------------------------------------------------------------------------------------------------------------\n";

    bool found = false;
    for (const auto& i : issues) {
        const EventSchedule* event = nullptr;
        for (const auto& e : events) {
            if (e.eventId == i.eventID) { event = &e; break; }
        }
        if (!event) continue;

        if (role == STAFF || (role == HOST && event->host.userID == userID)) {
            cout << left << setw(10) << i.issueID
                << setw(10) << i.eventID
                << setw(40) << event->eventName
                << setw(20) << i.reportedBy
                << setw(40) << i.description << endl;
            found = true;
        }
    }

    if (!found) cout << "No issues available.\n";
    cout << "=====================================================================================================================\n";
    pause();
}

void showAllFeedback(const vector<EventSchedule>& events, const vector<Feedback>& feedbacks, UserRole role, const string& userID) {
    clearScreen();
    cout << "=====================================================================================================================\n";
    cout << "                                                   ALL FEEDBACKS                                            \n";
    cout << "=====================================================================================================================\n";

    cout << left << setw(12) << "FeedbackID"
        << setw(10) << "EventID"
        << setw(10) << "Event Name"
        << setw(50) << "Comments" << endl;
    cout << "---------------------------------------------------------------------------------------------------------------------\n";

    bool found = false;
    for (const auto& f : feedbacks) {
        const EventSchedule* event = nullptr;
        for (const auto& e : events) {
            if (e.eventId == f.eventID) { event = &e; break; }
        }
        if (!event) continue;

        if (role == STAFF || (role == HOST && event->host.userID == userID) || (role == GUEST && trim(f.contact) == trim(userID))) {
            cout << left << setw(12) << f.feedbackID
                << setw(10) << f.eventID
                << setw(40) << event->eventName
                << setw(50) << f.comments << endl;
                found = true;
        }
    }

    if (!found) cout << "No feedbacks available.\n";
        cout << "=====================================================================================================================\n";
        pause();
}

void showEventIssues(const EventSchedule& event, const vector<Issue>& issues) {
    clearScreen();
    cout << "================================================================================\n";
    cout << "                        ISSUES FOR EVENT [ID: " << event.eventId << "]                 \n";
    cout << "================================================================================\n";

    cout << left << setw(10) << "IssueID" << setw(40) << "Description" << endl;
    cout << "--------------------------------------------------------------------------------\n";

    int count = 0;
    for (const auto& i : issues) {
        if (i.eventID == event.eventId) {
            cout << left << setw(10) << i.issueID << setw(40) << i.description << endl;
            count++;
        }
    }

    if (count == 0) {
        cout << "No issues for this event.\n";
    }

    cout << "================================================================================\n";
    pause();
}

void showEventFeedback(const EventSchedule& event, const vector<Feedback>& feedbacks) {
    clearScreen();
    cout << "================================================================================\n";
    cout << "                       FEEDBACK FOR EVENT [ID: " << event.eventId << "]                \n";
    cout << "================================================================================\n";

    cout << left << setw(12) << "FeedbackID" << setw(60) << "Comments" << endl;
    cout << "--------------------------------------------------------------------------------\n";

    int count = 0;
    for (const auto& f : feedbacks) {
        if (f.eventID == event.eventId) {
            cout << left << setw(12) << f.feedbackID << setw(60) << f.comments << endl;
            count++;
        }
    }

    if (count == 0) {
        cout << "No feedback for this event.\n";
    }

    cout << "================================================================================\n";
    pause();
}


void deleteIssue(vector<Issue>& issues, vector<EventSchedule>& events) {
    if (issues.empty()) {
        cout << "No issues to delete.\n";
        pause();
        return;
    }

    while (true) {
        clearScreen();
        cout << "================================================================================\n";
        cout << "                               DELETE ISSUES                                     \n";
        cout << "================================================================================\n";

        cout << left << setw(5) << "No"
            << setw(10) << "IssueID"
            << setw(10) << "EventID"
            << setw(30) << "Event Name"
            << setw(40) << "Description" << endl;
        cout << "--------------------------------------------------------------------------------\n";

        for (int i = 0; i < issues.size(); i++) {
            const EventSchedule* e = nullptr;
            for (const auto& ev : events) {
                if (ev.eventId == issues[i].eventID) { e = &ev; break; }
            }
            cout << left << setw(5) << (i + 1)
                << setw(10) << issues[i].issueID
                << setw(10) << issues[i].eventID
                << setw(30) << (e ? e->eventName : "Unknown")
                << setw(40) << issues[i].description << endl;
        }

        cout << "--------------------------------------------------------------------------------\n";
        string issueID;
        cout << "Enter Issue ID to delete (0 to cancel): ";
        cin >> issueID;
        if (issueID == "0") return;

        int index = -1;
        for (int i = 0; i < issues.size(); i++) {
            if (issues[i].issueID == issueID) { index = i; break; }
        }
        if (index == -1) { cout << "Invalid Issue ID.\n"; pause(); continue; }

        Issue selectedIssue = issues[index];
        EventSchedule* event = nullptr;
        for (auto& ev : events) { if (ev.eventId == selectedIssue.eventID) { event = &ev; break; } }

        clearScreen();
        cout << "================================================================================\n";
        cout << "                        DELETE CONFIRMATION                                           \n";
        cout << "================================================================================\n";
        cout << left << setw(12) << "IssueID" << setw(12) << "EventID" << setw(40) << "Event Name" << setw(50) << "Description" << endl;
        cout << "--------------------------------------------------------------------------------\n";
        cout << left << setw(12) << selectedIssue.issueID
            << setw(12) << selectedIssue.eventID
            << setw(40) << (event ? event->eventName : "Unknown")
            << setw(50) << selectedIssue.description << endl;
        cout << "--------------------------------------------------------------------------------\n";

        char confirm;
        cout << "Confirm delete? (Y/N): "; cin >> confirm;
        if (confirm == 'Y' || confirm == 'y') {
            issues.erase(issues.begin() + index);
            cout << "Issue deleted successfully.\n";
            pause();
            return;
        }
    }
}

void deleteFeedback(vector<Feedback>& feedbacks, vector<EventSchedule>& events) {
    if (feedbacks.empty()) {
        cout << "No feedback to delete.\n";
        pause();
        return;
    }

    while (true) {
        clearScreen();
        cout << "================================================================================\n";
        cout << "                               DELETE FEEDBACK                                   \n";
        cout << "================================================================================\n";

        cout << left << setw(5) << "No"
            << setw(12) << "FeedbackID"
            << setw(10) << "EventID"
            << setw(30) << "Event Name"
            << setw(50) << "Comments" << endl;
        cout << "--------------------------------------------------------------------------------\n";

        for (int i = 0; i < feedbacks.size(); i++) {
            const EventSchedule* e = nullptr;
            for (const auto& ev : events) { if (ev.eventId == feedbacks[i].eventID) { e = &ev; break; } }
            cout << left << setw(5) << (i + 1)
                << setw(12) << feedbacks[i].feedbackID
                << setw(10) << feedbacks[i].eventID
                << setw(30) << (e ? e->eventName : "Unknown")
                << setw(50) << feedbacks[i].comments << endl;
        }

        cout << "--------------------------------------------------------------------------------\n";
        string feedbackID;
        cout << "Enter Feedback ID to delete (0 to cancel): ";
        cin >> feedbackID;
        if (feedbackID == "0") return;

        int index = -1;
        for (int i = 0; i < feedbacks.size(); i++) {
            if (feedbacks[i].feedbackID == feedbackID) { index = i; break; }
        }
        if (index == -1) { cout << "Invalid Feedback ID.\n"; pause(); continue; }

        Feedback selectedFeedback = feedbacks[index];
        EventSchedule* event = nullptr;
        for (auto& ev : events) { 
            if (ev.eventId == selectedFeedback.eventID) { 
                event = &ev; 
                break; 
            } 
        }

        clearScreen();
        cout << "================================================================================\n";
        cout << "                            DELETE CONFIRMATION                                           \n";
        cout << "================================================================================\n";
        cout << left << setw(12) << "FeedbackID" << setw(12) << "EventID" << setw(40) << "Event Name" << setw(50) << "Comments" << endl;
        cout << "--------------------------------------------------------------------------------\n";
        cout << left << setw(12) << selectedFeedback.feedbackID
            << setw(12) << selectedFeedback.eventID
            << setw(40) << (event ? event->eventName : "Unknown")
            << setw(50) << selectedFeedback.comments << endl;
        cout << "--------------------------------------------------------------------------------\n";

        char confirm;
        cout << "Confirm delete? (Y/N): ";
        cin >> confirm;

        if (confirm == 'Y' || confirm == 'y') {
            feedbacks.erase(feedbacks.begin() + index);
            cout << "Feedback deleted successfully.\n";
            pause();
            return;
        }
        else if (confirm == 'N' || confirm == 'n') {
            cout << "Deletion cancelled.\n";
            char confirm2;
            cout << "Do you want to continue deleting other feedback? (Y/N): ";
            cin >> confirm2;
            if (confirm2 == 'Y' || confirm2 == 'y') {
                continue;
            }
            else {
                cout << "Returning back...\n";
                pause();
                return;
            }
        }
        else {
            cout << "Invalid input. Please enter Y or N.\n";
            pause();
        }
    }
}

void showGuestFeedback(const vector<EventSchedule>& events, const vector<Feedback>& feedbacks, const string& guestContact) {
    clearScreen();
    cout << "================================================================================\n";
    cout << "|                       Your Feedback History                                   |\n";
    cout << "================================================================================\n";
    cout << left << setw(40) << "Event Name"
        << setw(50) << "Comments" << endl;
    cout << "--------------------------------------------------------------------------------\n";

    bool found = false;
    for (const auto& f : feedbacks) {
        if (f.contact == guestContact) { 
            const EventSchedule* event = nullptr;
            for (const auto& e : events) {
                if (e.eventId == f.eventID) { event = &e; break; }
            }

            if (event) {
                cout << left << setw(40) << event->eventName
                    << setw(50) << f.comments << endl;
                found = true;
            }
        }
    }

    if (!found) {
        cout << "You have not provided feedback for any events yet.\n";
    }

    cout << "================================================================================\n";
    pause();
}

void issueFeedbackEventID(const vector<EventSchedule>& events, const vector<Issue>& issues, const vector<Feedback>& feedbacks, bool isIssue, UserRole role, const string& userID) {
    clearScreen();
    cout << "==================================================================" << endl;
    cout << "                    REPORTED " << (isIssue ? "ISSUES" : "FEEDBACKS") << endl;
    cout << "==================================================================" << endl;

    vector<int> availableIndices;
    cout << left << setw(10) << "EventID" << setw(40) << "Event Name" << setw(15) << "Status" << endl;
    cout << "------------------------------------------------------------------" << endl;

    for (int i = 0; i < events.size(); i++) {
        const auto& e = events[i];
        if (role == STAFF || (role == HOST && e.host.userID == userID)) {
            cout << left << setw(10) << e.eventId
                << setw(40) << e.eventName
                << setw(15) << e.eventStatus << endl;
            availableIndices.push_back(i);
        }
    }

    if (availableIndices.empty()) {
        cout << "No events available for you to view.\n";
        cout << "==================================================================" << endl;
        pause();
        return;
    }

    cout << "------------------------------------------------------------------" << endl;

    int index = findEventByIDWithStatuses(events, string("Enter Event ID to view") + (isIssue ? " issues " : " feedbacks ") + "details (0 to cancel):", { "Ongoing", "Completed" });
    if (index == -1) {
        cout << "\nReturning back...\n";
        pause();
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

    const EventSchedule& selectedEvent = events[index];

    if (!(role == STAFF || (role == HOST && selectedEvent.host.userID == userID))) {
        cout << "You are not authorized to view this event.\n";
        pause();
        return;
    }

    if (isIssue) {
        showEventIssues(selectedEvent, issues); 
    }
    else {
        showEventFeedback(selectedEvent, feedbacks);  
    }
}

// ------------------------ Menu --------------------------------------

void showDetails(const vector<EventSchedule>& events, const vector<Issue>& issues, const vector<Feedback>& feedbacks, bool isIssue, UserRole role, const string& userID)
{
    string choice;
    do {
        clearScreen();
        cout << "------------------------------------------------------------\n";
        cout << "      VIEW " << (isIssue ? "ISSUES" : "FEEDBACKS") << " MENU\n";
        cout << "------------------------------------------------------------\n";
        cout << "[1] View All " << (isIssue ? "Issues" : "Feedbacks") << "\n";
        cout << "[2] View by Event ID\n";
        cout << "[0] Back\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (!checkDigit(choice) || stoi(choice) < 0 || stoi(choice) > 2) {
            errorMessageNumber();
            pause();
            continue;
        }

        switch (stoi(choice)) {
        case 1:
            if (isIssue) {
                showAllIssues(events, issues, role, userID);
            }
            else {
                showAllFeedback(events, feedbacks, role, userID);
            }
            break;
        case 2: 
            issueFeedbackEventID(events, issues, feedbacks, isIssue, role, userID);
            break;
        case 0:
            return;
        }
    } while (choice != "0");
}

// ------------------------ Attendance --------------------------------------

void viewAttendance(const vector<Registration>& regs, const vector<EventSchedule>& events, UserRole role, const string& userID) {
    vector<EventSchedule> filteredEvents = getFilterEvent(events, userID);
    displayEventsTable(filteredEvents, regs);
    int index = findEventByIDWithStatuses(filteredEvents, "Enter Event ID to view the event's attendance (0 to cancel): ", { "Ongoing", "Completed" });
    if (index == -1) {
        cout << "Returning back...\n";
        pause();
        return;
    }

    clearScreen();
    cout << "======================================================================================================================" << endl;
    cout << "                                        PARTICIPANTS ATTENDANCE                                                   " << endl;
    cout << "======================================================================================================================" << endl;
    cout << left << setw(5) << "No"
        << setw(25) << "Name"
        << setw(15) << "Contact"
        << setw(30) << "Meal"
        << setw(20) << "Allergies"
        << setw(12) << "Attendance" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------" << endl;

    int count = 1;
    for (const auto& r : regs) {
        if (r.eventID == filteredEvents[index].eventId) {
            for (const auto& p : r.participants) {
                string name = p.name.empty() ? "-" : p.name;
                string contact = p.contact.empty() ? "-" : p.contact;
                string meals = p.meal.empty() || (p.meal.size() == 1 && p.meal[0] == "-") ? "-" : "";
                for (int j = 0; j < p.meal.size(); j++) {
                    if (p.meal[j] != "-") {
                        if (j != 0) meals += "/";
                        meals += p.meal[j];
                    }
                }
                string allergies = p.allergyDetails.empty() || (p.allergyDetails.size() == 1 && *p.allergyDetails.begin() == "-") ? "-" : "";
                bool first = true;
                for (const auto& a : p.allergyDetails) {
                    if (a != "-") {
                        if (!first) allergies += ",";
                        allergies += a;
                        first = false;
                    }
                }
                string status = (p.name.empty() && p.contact.empty()) ? "(Reserved)" : (p.isAttend ? "[P] Present" : "[A] Absent");

                cout << left << setw(5) << count++
                    << setw(25) << name
                    << setw(15) << contact
                    << setw(30) << meals
                    << setw(20) << allergies
                    << setw(12) << status << endl;
            }
        }
    }

    cout << "======================================================================================================================" << endl;
    pause();
}
void markAttendance(const vector<EventSchedule>& events, vector<Registration>& regs, UserRole role, const string& userID) {
    vector<EventSchedule> filteredEvents = getFilterEvent(events, userID);
    displayEventsTable(filteredEvents, regs);
    int index = findEventByIDWithStatuses(filteredEvents, "Enter Event ID to mark participant attendance (0 to cancel): ", { "Ongoing", "Completed" });
    if (index == -1) {
        cout << "Returning back...\n";
        pause();
        return;
    }
    clearScreen();
    cin.ignore();

    for (auto& r : regs) {
        if (r.eventID == filteredEvents[index].eventId) {
            cout << "======================================================================================================================" << endl;
            cout << "                                        PARTICIPANTS LIST                                                        " << endl;
            cout << "======================================================================================================================" << endl;
            cout << left << setw(5) << "No"
                << setw(25) << "Name"
                << setw(15) << "Contact"
                << setw(20) << "Meal"
                << setw(20) << "Allergies"
                << setw(12) << "Attendance" << endl;
            cout << "----------------------------------------------------------------------------------------------------------------------" << endl;

            for (auto& p : r.participants) {
                if (p.name.empty() && p.contact.empty()) {
                    p.meal.clear();
                    p.allergyDetails.clear();
                    p.isAttend = false; // Ensure reserved spots are marked Absent
                }
            }

            for (int i = 0; i < r.participants.size(); i++) {
                const Participant& p = r.participants[i];
                string name = p.name.empty() ? "-" : p.name;
                string contact = p.contact.empty() ? "-" : p.contact;
                string meals = p.meal.empty() || (p.meal.size() == 1 && p.meal[0] == "-") ? "-" : "";
                for (int j = 0; j < p.meal.size(); j++) {
                    if (p.meal[j] != "-") {
                        if (j != 0) meals += "/";
                        meals += p.meal[j];
                    }
                }
                string allergies = p.allergyDetails.empty() || (p.allergyDetails.size() == 1 && *p.allergyDetails.begin() == "-") ? "-" : "";
                bool first = true;
                for (const auto& a : p.allergyDetails) {
                    if (a != "-") {
                        if (!first) allergies += ",";
                        allergies += a;
                        first = false;
                    }
                }
                string status = (p.name.empty() && p.contact.empty()) ? "(Reserved)" : (p.isAttend ? "[P] Present" : "[A] Absent");

                cout << left << setw(5) << (i + 1)
                    << setw(25) << name
                    << setw(15) << contact
                    << setw(20) << meals
                    << setw(20) << allergies
                    << setw(12) << status << endl;
            }

            cout << "======================================================================================================================" << endl;
            cout << "Enter participant numbers to toggle attendance (comma separated, e.g., 1,3,5) (or enter 0 to exit): ";
            string input;
            getline(cin, input);
            if (input == "0") {
                cout << "Returning...\n";
                pause();
                writeAttendanceToFile("attendances.txt", regs);
                return;
            }
            stringstream ss(input);
            string token;
            bool validInput = true;
            while (getline(ss, token, ',')) {
                if (!checkDigit(token)) {
                    errorMessageNumber();
                    validInput = false;
                    continue;
                }
                int num = stoi(token);
                if (num < 1 || num > r.participants.size()) {
                    cout << "Invalid participant number: " << num << endl;
                    validInput = false;
                    continue;
                }
                if (r.participants[num - 1].name.empty() && r.participants[num - 1].contact.empty()) {
                    cout << "Participant #" << num << " is a reserved spot and cannot be marked as Present.\n";
                    validInput = false;
                    continue;
                }
                r.participants[num - 1].isAttend = !r.participants[num - 1].isAttend;
            }
            if (!validInput) {
                cout << "Some inputs were invalid. Please try again.\n";
                pause();
            }
            else {
                cout << "Attendance updated successfully.\n";
                writeAttendanceToFile("attendances.txt", regs);
                pause();
            }
        }
    }
}
void manageAttendance(const vector<EventSchedule>& events, vector<Registration>& regs, UserRole role, const string& userID) {
    vector<EventSchedule> filteredEvents = getFilterEvent(events, userID);
    displayEventsTable(filteredEvents, regs);
    int index = findEventByIDWithStatuses(filteredEvents, "Enter Event ID to manage attendance (0 to cancel): ", { "Ongoing", "Completed" });
    if (index == -1) {
        cout << "Returning back...\n";
        pause();
        return;
    }

    Registration* selectedReg = nullptr;
    for (auto& r : regs) {
        if (r.eventID == filteredEvents[index].eventId) {
            selectedReg = &r;
            break;
        }
    }

    if (!selectedReg) {
        cout << "No participants registered for this event.\n";
        pause();
        return;
    }

    for (auto& p : selectedReg->participants) {
        if (p.name.empty() && p.contact.empty()) {
            p.meal.clear();
            p.allergyDetails.clear();
            p.isAttend = false; // Ensure reserved spots are marked Absent
        }
    }

    while (true) {
        clearScreen();
        cout << "======================================================================================================================" << endl;
        cout << "                                        PARTICIPANTS LIST                                                        " << endl;
        cout << "======================================================================================================================" << endl;
        cout << left << setw(5) << "No"
            << setw(25) << "Name"
            << setw(15) << "Contact"
            << setw(20) << "Meal"
            << setw(20) << "Allergies"
            << setw(12) << "Attendance" << endl;
        cout << "----------------------------------------------------------------------------------------------------------------------" << endl;

        for (int i = 0; i < selectedReg->participants.size(); i++) {
            const Participant& p = selectedReg->participants[i];
            string name = p.name.empty() ? "-" : p.name;
            string contact = p.contact.empty() ? "-" : p.contact;
            string meals = p.meal.empty() || (p.meal.size() == 1 && p.meal[0] == "-") ? "-" : "";
            for (int j = 0; j < p.meal.size(); j++) {
                if (p.meal[j] != "-") {
                    if (j != 0) meals += "/";
                    meals += p.meal[j];
                }
            }
            string allergies = p.allergyDetails.empty() || (p.allergyDetails.size() == 1 && *p.allergyDetails.begin() == "-") ? "-" : "";
            bool first = true;
            for (const auto& a : p.allergyDetails) {
                if (a != "-") {
                    if (!first) allergies += ",";
                    allergies += a;
                    first = false;
                }
            }
            string status = (p.name.empty() && p.contact.empty()) ? "(Reserved)" : (p.isAttend ? "[P] Present" : "[A] Absent");

            cout << left << setw(5) << (i + 1)
                << setw(25) << name
                << setw(15) << contact
                << setw(20) << meals
                << setw(20) << allergies
                << setw(12) << status << endl;
        }

        cout << "======================================================================================================================" << endl;
        cout << "Enter participant numbers to toggle attendance (comma separated, 0 to finish): ";
        string input;
        getline(cin, input);
        if (input == "0") {
            writeAttendanceToFile("attendances.txt", regs);
            break;
        }

        stringstream ss(input);
        string token;
        bool validInput = true;
        while (getline(ss, token, ',')) {
            if (!checkDigit(token)) {
                errorMessageNumber();
                validInput = false;
                continue;
            }
            int num = stoi(token);
            if (num < 1 || num > selectedReg->participants.size()) {
                cout << "Invalid participant number: " << num << endl;
                validInput = false;
                continue;
            }
            if (selectedReg->participants[num - 1].name.empty() && selectedReg->participants[num - 1].contact.empty()) {
                cout << "Participant #" << num << " is a reserved spot and cannot be marked as Present.\n";
                validInput = false;
                continue;
            }
            selectedReg->participants[num - 1].isAttend = !selectedReg->participants[num - 1].isAttend;
        }
        if (!validInput) {
            cout << "Some inputs were invalid. Please try again.\n";
            pause();
        }
        else {
            cout << "Attendance updated successfully.\n";
            pause();
        }
    }
}



// ------------------------ Menu --------------------------------------
void mainEventMonitoringMenu(vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedbacks, vector<Registration>&regs, UserRole role, const string& userID)
{
    string choice;
    do {
        readCreatedEventFile("events.txt", events);
        readIssuesFromFile("issues.txt", issues);
        readFeedbacksFromFile("feedbacks.txt", feedbacks);
        readRegistrationFile("registrations.txt", regs);
        readAttendanceFromFile("attendances.txt", regs);
        clearScreen();
        cout << "=====================================\n";
        cout << "        EVENT MONITORING MENU \n";
        cout << "=====================================\n";

        if (role == STAFF) {
            cout << "[1] Event Status\n"; 
            cout << "[2] Issue Management\n"; 
            cout << "[3] Feedback Management\n"; 
            cout << "[4] Attendance Management\n"; 
        }
        else if (role == HOST) {
            cout << "[1] View events by status\n";
            cout << "[2] Report an Issue\n";
            cout << "[3] Show Issues (All/Specific)\n";
            cout << "[4] Add Feedback\n";
            cout << "[5] Show Feedbacks (All/Specific)\n";
            cout << "[6] Mark Attendance\n";
            cout << "[7] Show Attendance\n";
        }

        cout << "[0] Exit\n" << endl;
        cout << "Choose an option: ";
        cin >> choice;

        if (!checkDigit(choice)) {
            errorMessageNumber();
            pause();
            continue;
        }

        int c = stoi(choice);

        string action;

        if (role == STAFF) {
            switch (c) {
            case 1:
                while (true) {
                    clearScreen();
                    cout << "=====================================\n";
                    cout << "     EVENT STATUS MANAGEMENT MENU \n";
                    cout << "=====================================\n";
                    cout << "[1] View events by status\n";
                    cout << "[2] Quick update event status\n";
                    cout << "[0] Exit\n" << endl;
                    cout << "Choose an option: ";
                    cin >> action;

                    if (!checkDigit(action)) {
                        errorMessageNumber();
                        pause();
                        continue;
                    }
                    else break;
                }
                if (action == "0") break;

                switch (stoi(action)) {
                case 1:
                    readCreatedEventFile("events.txt", events);
                    clearScreen();
                    viewStatusEvent(events, issues, feedbacks, regs);
                    break;
                case 2:
                    clearScreen();
                    readCreatedEventFile("events.txt", events);
                    quickUpdateEventStatus(events, issues, feedbacks, regs);
                    writeCreatedEventFile("events.txt", events);
                    break;
                }
                break;
            case 2: 
                while (true) {
                    clearScreen();
                    cout << "=====================================\n";
                    cout << "      EVENT ISSUES MANAGEMENT MENU \n";
                    cout << "=====================================\n";
                    cout << "[1] Show Issues (All/Specific)\n";
                    cout << "[2] Report an Issue\n";
                    cout << "[3] Edit Issues\n";
                    cout << "[4] Delete Issue\n";
                    cout << "[0] Exit\n" << endl;
                    cout << "Choose an option: ";
                    cin >> action;

                    if (!checkDigit(action)) {
                        errorMessageNumber();
                        pause();
                        continue;
                    }
                    else break;
                }
                if (action == "0") break;

                switch (stoi(action)) {
                //True = issues
                //False = feedbacks
                case 1:
                    clearScreen();
                    showDetails(events, issues, feedbacks, true, role, userID);
                    break;
                case 2:
                    clearScreen();
                    addIssue(issues, events, role);
                    writeIssuesToFile("issues.txt", issues);
                    break;
                case 3:
                    clearScreen();
                    editIssue(issues, events);
                    writeIssuesToFile("issues.txt", issues);
                    break;
                case 4:
                    clearScreen();
                    deleteIssue(issues, events);
                    writeIssuesToFile("issues.txt", issues);
                    break;
                }
                break;
            case 3: 
                while (true) {
                    clearScreen();
                    cout << "=====================================\n";
                    cout << "    EVENT FEEDBACK MANAGEMENT MENU \n";
                    cout << "=====================================\n";
                    cout << "[1] Show Feedbacks (All/Specific)\n";
                    cout << "[2] Edit Feedback\n";
                    cout << "[3] Delete Feedback\n";
                    cout << "[0] Exit\n" << endl;
                    cout << "Choose an option: ";
                    cin >> action;

                    if (!checkDigit(action)) {
                        errorMessageNumber();
                        pause();
                        continue;
                    }
                    else break;
                }
                if (action == "0") break;
                switch (stoi(action)) {
                case 1:
                    clearScreen();
                    showDetails(events, issues, feedbacks, false, role, userID);
                    break;
                case 2:
                    clearScreen();
                    editFeedback(feedbacks, events);
                    writeFeedbacksToFile("feedbacks.txt", feedbacks);
                    break;
                case 3:
                    clearScreen();
                    deleteFeedback(feedbacks, events);
                    writeFeedbacksToFile("feedbacks.txt", feedbacks);
                    break;
                }
                break;
            case 4:
                while (true) {
                    clearScreen();
                    cout << "=====================================\n";
                    cout << "     ATTENDANCE MANAGEMENT MENU \n";
                    cout << "=====================================\n";
                    cout << "[1] Show Attendance\n";
                    cout << "[2] Add Attendance\n";
                    cout << "[3] Manage Attendance (Edit/Delete)\n";
                    cout << "[0] Exit\n" << endl;
                    cout << "Choose an option: ";
                    cin >> action;

                    if (!checkDigit(action)) {
                        errorMessageNumber();
                        pause();
                        continue;
                    }
                    else break;
                }
                if (action == "0") break;
                switch (stoi(action)) {
                case 1:
                    clearScreen();
                    viewAttendance(regs, events, role, userID);
                    break;
                case 2:
                    clearScreen();
                    markAttendance(events, regs, role, userID);
                    writeAttendanceToFile("attendances.txt", regs);
                    break;
                case 3:
                    clearScreen();
                    manageAttendance(events, regs, role, userID);
                    writeAttendanceToFile("attendances.txt", regs);
                    break;
                }
                break;
            case 0: return;
            default: errorMessageNumber(); pause();
            }
        }
        else if (role == HOST) {
            switch (c) {
            case 1:
                clearScreen();
                selectEventStatus();
                break;
            case 2:
                clearScreen();
                addIssue(issues, events, role);
                writeIssuesToFile("issues.txt", issues);
                break;
            case 3:
                clearScreen();
                showDetails(events, issues, feedbacks, true, role, userID);
                break;
            case 4:
                clearScreen();
                addFeedback(feedbacks, events, userID, role);
                writeFeedbacksToFile("feedbacks.txt", feedbacks);
                break;
            case 5:
                clearScreen();
                showDetails(events, issues, feedbacks, false, role, userID);
                break;
            case 6:
                clearScreen();
                markAttendance(events, regs, role, userID);
                writeAttendanceToFile("attendances.txt", regs);
            case 7:
                clearScreen();
                viewAttendance(regs, events, role, userID);
                break;
            case 0: return;
            default: errorMessageNumber(); pause();
            }
        }

    } while (choice != "0");
}



