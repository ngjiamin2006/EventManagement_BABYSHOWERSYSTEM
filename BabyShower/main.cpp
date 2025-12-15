#include "DataStructure.h"
#include "EventMonitoring.h"
#include "EventRegistration.h"
#include "EventBooking.h"
#include "EventMarketing.h"
#include "GiftRegistration.h"
#include "report.h"
#include "Utils.h"
#include <iomanip>
#include <iostream>
#include <algorithm>
#include <cctype> //Toupper

using namespace std;

string generateHostUserID(const vector<Host>& hosts) {
    int maxID = 0;

    for (const auto& h : hosts) {
        int num = stoi(h.userID.substr(1)); // remove 'H'
        if (num > maxID) {
            maxID = num;

        }
    }

    stringstream ss;
    ss << "H" << setw(3) << setfill('0') << (maxID + 1);
    return ss.str();
}



void registerAccount(vector<Host>& hosts) {
    clearScreen();
    cout << "==================== Host Registration ====================\n";

    Host newHost;

    cin.ignore();
    cout << "Enter your full name: ";
    getline(cin, newHost.hostName);
    newHost.hostName = trim(newHost.hostName);

    cout << "Enter your contact number (with -): ";
    getline(cin, newHost.hostContact);
    newHost.hostContact = trim(newHost.hostContact);

    while (!checkPhone(newHost.hostContact)) {
        validFormat();
        cout << "Enter your contact number again: ";
        getline(cin, newHost.hostContact);
        newHost.hostContact = trim(newHost.hostContact);
    }

    cout << "\nPlease review your details:\n";
    cout << "Full Name: " << newHost.hostName << endl;
    cout << "Contact Number: " << newHost.hostContact << endl;

    string confirm;
    while (true) {
        cout << "Are these details correct? (Y/N): ";
        cin >> confirm;
        confirm = trim(confirm);
        for (auto& c : confirm) c = toupper(c);

        if (confirm == "Y") {
            newHost.userID = generateHostUserID(hosts);

            hosts.push_back(newHost);

            ofstream outfile("hosts.txt", ios::app);
            if (outfile.is_open()) {
                outfile << newHost.userID << "|" << newHost.hostName << "|" << newHost.hostContact << "\n";
                outfile.close();
                cout << "\nRegistration successful!\n";
                cout << "Your auto-generated User ID: " << newHost.userID << endl;
                cout << "Please login with your user ID and your contact number (with -)" << endl;
                pause();
            }
            else {
                cout << "Failed to save host info.\n";
                pause();
            }
            break;
        }
        else if (confirm == "N") {
            cout << "Registration cancelled. Please restart the registration process.\n";
            pause();
            break;
        }
        else {
            cout << "Invalid input. Please enter Y or N.\n";
        }
    }
}

void ensureFileExists(const std::string& filename) {
    ifstream infile(filename);
    if (!infile.good()) {
        ofstream outfile(filename);  // creates empty file
        if (outfile.is_open()) {
            std::cout << "Created missing file: " << filename << "\n";
            outfile.close();
        }
        else {
            std::cerr << "Error creating file: " << filename << "\n";
        }
    }
}

void editEventMarketing() {
    int choice;
    while (true) {
        cout << "\n=== Edit Event Marketing (Staff/Manager) ===\n";
        cout << "[1] Edit Upcoming Event\n";
        cout << "[2] Edit Date\n";
        cout << "[3] Edit Venue\n";
        cout << "[4] Edit Promotion\n";
        cout << "[5] Edit Featured Guest\n";
        cout << "[6] Edit Countdown Days\n";
        cout << "[7] Add Testimonial\n";
        cout << "[8] Add Sponsor\n";
        cout << "[9] Add Activity\n";
        cout << "[0] Exit Editing\n";
        cout << "===========================================\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 0) break;

        switch (choice) {
        case 1: cout << "Enter new event name: "; getline(cin, marketingData.upcomingEvent); break;
        case 2: cout << "Enter new date: "; getline(cin, marketingData.date); break;
        case 3: cout << "Enter new venue: "; getline(cin, marketingData.venue); break;
        case 4: cout << "Enter new promotion: "; getline(cin, marketingData.promotion); break;
        case 5: cout << "Enter new featured guest: "; getline(cin, marketingData.featuredGuest); break;
        case 6: cout << "Enter days left: "; cin >> marketingData.daysLeft; cin.ignore(); break;
        case 7: { string t; cout << "Enter testimonial: "; getline(cin, t); marketingData.testimonials.push_back(t); break; }
        case 8: { string s; cout << "Enter sponsor: "; getline(cin, s); marketingData.sponsors.push_back(s); break; }
        case 9: { string a; cout << "Enter activity: "; getline(cin, a); marketingData.activities.push_back(a); break; }
        default: cout << "Invalid choice!\n"; break;
        }
    }
}

void guestLogin(vector<EventSchedule>& events, vector<Feedback>& feedbacks, vector<Registration> regs, UserRole& role) {
    clearScreen();
    const EventSchedule* matchedEvent = nullptr;

    string name, contact;
    while (true) {
        cout << "=====================================\n";
        cout << "          GUEST LOGIN MENU \n";
        cout << "=====================================\n";

        //Host's name
        cout << "Enter the event's host name (with space, Eg. Lee Ook Ming) (0 to exit): ";
        cin.ignore();
        getline(cin, name);

        name = toLower(trim(name));

        if (name.empty()) {
            cout << "Host name cannot be empty. Please try again." << endl;
            pause();
            continue;
        }

        if (name == "0") {
            cout << "Exiting...";
            pause();
            return;
        }

        matchedEvent = nullptr;
        for (const auto& e : events) {
            if (toLower(trim(e.host.hostName)) == name) {
                matchedEvent = &e;
                break;
            }
        }
        if (!matchedEvent) {
            cout << "No event found with the host name '" << name << "'." << endl;
            cout << "Please enter the correct name" << endl;
            pause();
            continue;
        }
        else {
            role = GUEST;
            break;
        }
    }

    //Contact number (Participant's one)
    while (true) {
        cout << "Enter your contact number (with -)(0 to stop): ";
        getline(cin, contact);
        contact = trim(contact);
        if (contact == "0") {
            cout << "Exiting..";
            pause();
            break;
        }

        if (contact.empty()) {
            cout << "Contact number cannot be empty. Please try again." << endl;
            pause();
            continue;
        }
        else if (!checkPhone(contact)) {
            validFormat();
            cout << "Correct format example: 012-2322122"; //i delete the space between 2322122 to match with regex
            pause();
            continue;
        }

        const Participant* matchedParticipant = nullptr;
        bool validContact = false;
        for (const auto& r : regs) {
            if (r.eventID == matchedEvent->eventId) {
                for (const auto& p : r.participants) {
                    if (trim(p.contact) == trim(contact)) {
                        matchedParticipant = &p;
                        validContact = true;
                        break;
                    }
                }
                break;
            }
        }
        if (!validContact) {
            cout << "Invalid contact number or you are not registered for this event. Input: " << contact << endl;
            cout << "Please input the correct phone number" << endl;
            pause();
            continue;
        }
        else {
            int option;
            clearScreen();
            showEventMarketing("Guest Page");
            while (true) {
                cout << "================================================================================\n";
                cout << "Successfully login! Welcome to '" << matchedEvent->eventName << "' host by '" << matchedEvent->host.hostName << "'!" << endl;
                cout << "================================================================================\n";
                cout << "1. Gift Registration\n2. Submit Feedbacks according to Event\n3. View Previously Feedback(s)" << endl;
                cout << endl;
                cout << "Select your option (0 to exit):";
                cin >> option;
                if (option == 0) {
                    cout << "Exiting..." << endl;
                    pause();
                    return;
                }
                else if (option == 1) {
                    clearScreen();
                    GiftMenu(matchedEvent->eventId, matchedParticipant->name);
                    pause();
                }
                else if (option == 2) {
                    clearScreen();
                    addFeedback(feedbacks, events, contact, role);
                    writeFeedbacksToFile("feedbacks.txt", feedbacks);
                    pause();
                }
                else if (option == 3) {
                    clearScreen();
                    showAllFeedback(events, feedbacks, role, contact);
                    writeFeedbacksToFile("feedbacks.txt", feedbacks);
                }
                else {
                    cout << "Invalid option. Please try again." << endl;
                    pause();
                }
            }

            break;
        }
    }
}

void staffOrHostLogin(vector<EventSchedule>& events, vector<Feedback>& feedbacks, vector<Issue>& issues,
    vector<Registration> regs, vector<Venue> venueList, vector<Vendor> vendorList,
    UserRole& role, string userID, bool isStaff) {
    string choice;
    while (true) {
        clearScreen();
        cout << "=============================================================" << endl;
        cout << "                        " << (isStaff ? "STAFF" : "HOST") << " MENU" << endl;
        cout << "=============================================================" << endl;
        cout << "[1] Event Booking\n";
        cout << "[2] Event Management\n";
        cout << "[3] Guest Management\n";

        if (isStaff) {
            cout << "[4] Event Report\n";
            cout << "[5] Edit Event Marketing\n";
        }

        cout << "[0] Exit\n";
        cout << "Enter your choice (Eg. 1): ";
        cin >> choice;

        if (!checkDigit(choice)) {
            errorMessageNumber();
            pause();
            continue;
        }
        else if (stoi(choice) == 0) {
            cout << "Logging out\n";
            pause();
            return;
        }
        else {
            switch (stoi(choice)) {
            case 1:
                mainMenu(venueList, vendorList, regs);
                break;
            case 2:
                mainEventMonitoringMenu(events, issues, feedbacks, regs, role, userID);
                break;
            case 3:
                mainRegistrationMenu(regs, events, issues, feedbacks, venueList, userID, role);
                break;
            case 4:
                if (isStaff)
                    displayReportMenu(events, issues, feedbacks, role, userID, venueList);
                else {
                    cout << "Invalid option. Please try again." << endl;
                    pause();
                }
                break;
            case 5:
                if (isStaff) {
                    clearScreen();
                    editEventMarketing();
                    pause();
                }
                else {
                    cout << "Invalid option. Please try again." << endl;
                    pause();
                }
                break;
            default:
                cout << "Invalid option. Please try again." << endl;
                pause();
            }
        }
    }
}



int main() { //Dickson

    vector<string> files = {
    "events.txt",
    "venues.txt",
    "vendors.txt",
    "issues.txt",
    "feedbacks.txt",
    "registrations.txt",
    "hosts.txt",
    "attendances.txt"
    };

    // Ensure all files exist before reading
    for (const auto& f : files) {
        ensureFileExists(f);
    }


    vector<EventSchedule> events;
    vector<Issue> issues;
    vector<Venue> venues;
    vector<Feedback> feedbacks;
    vector<Registration> regs;
    vector<Participant> partipants; //With registration file
    vector<Host> hosts;
    vector<Vendor> vendors;
    string userID;
    UserRole role;


    readCreatedEventFile("events.txt", events);
    loadVenuesFromFile("venues.txt", venues);
    loadVendorsFromFile("vendors.txt", vendors);
    readIssuesFromFile("issues.txt", issues);
    readFeedbacksFromFile("feedbacks.txt", feedbacks);
    readRegistrationFile("registrations.txt", regs);
    readHostFromFile("hosts.txt", hosts);



    while (true) {
        cout << R"(  
            ____        __             _____ __                                                               
           / __ )____ _/ /_  __  __   / ___// /_  ____ _      _____  _____                                    
          / __  / __ `/ __ \/ / / /   \__ \/ __ \/ __ \ | /| / / _ \/ ___/                                    
         / /_/ / /_/ / /_/ / /_/ /   ___/ / / / / /_/ / |/ |/ /  __/ /                                        
        /_____/\__,_/_.___/\__, /   /____/_/ /_/\____/|__/|__/\___/_/                                         
            __  ___       /____/                                     __     _____            __               
           /  |/  /___ _____  ____ _____ ____  ____ ___  ___  ____  / /_   / ___/__  _______/ /____  ____ ___ 
          / /|_/ / __ `/ __ \/ __ `/ __ `/ _ \/ __ `__ \/ _ \/ __ \/ __/   \__ \/ / / / ___/ __/ _ \/ __ `__ \
         / /  / / /_/ / / / / /_/ / /_/ /  __/ / / / / / /  __/ / / /     ___/ / /_/ (__  ) /_/  __/ / / / / /
        /_/  /_/\__,_/_/ /_/\__,_/\__, /\___/_/ /_/ /_/\___/_/ /_/\__/   /____/\__, /____/\__/\___/_/ /_/ /_/  
                                 /____/                                       /____/                          
        )" << endl;
        clearScreen();
        showEventMarketing("Main Menu");
        pause();
        cout << "Baby Shower Event Management System" << endl;
        cout << "================================" << endl;
        cout << "[1] Staff/Manager " << endl;
        cout << "[2] Customer " << endl; //Host
        cout << "[3] Guest" << endl; //Participants
        cout << "[4] New Customer" << endl;
        cout << "[5] Exit" << endl;
        cout << "================================" << endl;
        int topChoice = chooseOneToFive("Choose 1-5 (5 to exit): ");
        if (topChoice == 5) {
            cout << "Thank you!" << endl;
            cout << "Exiting..." << endl;
            return 0;
        }
        else if (topChoice == 3) { //Chloe -> Feedback purpose
            guestLogin(events, feedbacks, regs, role);
        }
        else if (topChoice == 4) {
            registerAccount(hosts);
        }

        else {
            UserRole role;
            string username, password;
            bool isStaff = false;
            cout << "\nEnter username/user ID (or 0 to exit): ";
            clearInputBuffer();
            getline(cin, username);
            username = trim(username);
            if (username == "0") break;
            cout << "Enter password: ";
            cin >> password;
            if (topChoice == 1 && username == "admin" && password == "admin123") { //Need to provide a section to exit 
                role = STAFF;
                userID = "";
                isStaff = true;
                staffOrHostLogin(events, feedbacks, issues, regs, venues, vendors, role, userID, isStaff);
            }
            else if (topChoice == 2) {
                const Host* matchedHost = nullptr;
                for (const auto& h : hosts) {
                    if (((toLower(h.userID) == toLower(username)) ||
                        (toLower(h.hostName) == toLower(username)) ||
                        (!h.username.empty() && toLower(h.username) == toLower(username))) &&
                        trim(h.hostContact) == trim(password)) {
                        matchedHost = &h;
                        role = HOST;
                        userID = matchedHost->userID;
                        isStaff = false;
                        break;
                    }
                }
                if (matchedHost) {
                    staffOrHostLogin(events, feedbacks, issues, regs, venues, vendors, role, userID, isStaff);
                }
                else {
                    cout << "Invalid user ID/host name/password";
                    pause();
                    continue;
                }
            }
            else {
                cout << "Invalid login. Exiting..." << endl;
                pause();

            }
        }
    }
    return 0;
}