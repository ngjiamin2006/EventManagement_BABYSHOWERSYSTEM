#include "EventRegistration.h"
#include "DataStructure.h"
#include "report.h"
#include "EventMonitoring.h"
#include "GiftRegistration.h"
#include "eventBooking.h"
#include "Utils.h"

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// =================== Individual Event Report ===================
void individualReport(const vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedback, const vector<Venue>& venueList) {
    string inputEID;

    while (true) {
        cout << "------------------------------------" << endl;
        cout << "      Individual Event Report       " << endl;
        cout << "------------------------------------" << endl;

        cout << "Enter Event ID (0 to exit): ";
        cin.ignore(10000, '\n');
        getline(cin, inputEID);

        if (inputEID == "0") {
            cout << "Returning to main report menu..." << endl;
            return;
        }

        // Find event
        const EventSchedule* foundEvent = nullptr;
        for (const auto& e : events) {
            if (e.eventId == inputEID) {
                foundEvent = &e;
                break;
            }
        }

        if (!foundEvent) {
            cout << "ERROR: Event ID " << inputEID << " not found." << endl;
            continue;
        }

        // Load gifts for this event
        vector<RegisteredGift> regGifts = loadRegisteredGifts(inputEID);

        // Event-specific report menu
        while (true) {
            cout << "\n1. Monitoring Report" << endl;
            cout << "2. Booking & Logistic Report" << endl;
            cout << "3. Gift Registration Report" << endl;
            cout << "4. Display All Reports" << endl;
            cout << "0. Exit" << endl;
            cout << "\nEnter your option: ";

            int option;
            if (cin >> option) {
                switch (option) {
                case 1:
                    monitoringReport(foundEvent, issues, feedback);
                    pause();
                    clearScreen();
                    break;
                case 2:
                    logisticsReport(foundEvent->eventId);
                    pause();
                    clearScreen();
                    break;
                case 3:
                    GiftRegistrationReport(foundEvent->eventId, regGifts);
                    pause();
                    clearScreen();
                    break;
                case 4:
                    monitoringReport(foundEvent, issues, feedback);
                    cout << "\n" << string(80, '=') << "\n";
                    pause();

                    bookingReport(foundEvent, venueList);
                    cout << "\n" << string(80, '=') << "\n";
                    pause();

                    GiftRegistrationReport(foundEvent->eventId, regGifts);
                    cout << "\n" << string(80, '=') << "\n";
                    pause();

                    logisticsReport(foundEvent->eventId);
                    pause();
                    clearScreen();
                    break;

                case 0:
                    cout << "Returning to event selection..." << endl;
                    return;

                default:
                    cout << "Invalid option. Please try again." << endl;
                }
            }
            else {
                cout << "ERROR: only number is acceptable." << endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }
    }
}

// =================== Overview Report ===================
void overviewReport(vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedbacks, UserRole role, const string& userID) {
    int option;
    while (true) {
        cout << "------------------------------------" << endl;
        cout << "       Events Overview Report       " << endl;
        cout << "------------------------------------" << endl;

        cout << "1. Event's feedback overview" << endl;
        cout << "2. Event's Issues overview" << endl;
        cout << "3. Logistics Summary Report" << endl;  // NEW OPTION
        cout << "0. Exit" << endl;
        cout << "SELECT YOUR OPTION: ";

        if (cin >> option) {
            switch (option) {
            case 1:
                clearScreen();
                showAllFeedback(events, feedbacks, role, userID);
                break;
            case 2:
                clearScreen();
                showAllIssues(events, issues, role, userID);
                break;
            case 3:  // NEW CASE FOR LOGISTICS SUMMARY
                clearScreen();
                logisticsSummaryReport();
                pause();
                clearScreen();
                break;
            case 0:
                return;
            default:
                cout << "Invalid selection." << endl;
                pause();
            }
        }
        else {
            cout << "ERROR: only number is acceptable." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

// =================== Monitoring Report ===================
void monitoringReport(const EventSchedule* foundEvent, vector<Issue>& issues, vector<Feedback>& feedback) {
    const int labelWidth = 18;
    const int valueWidth = 40;
    const int colWidth1 = 12;
    const int colWidth2 = 50;

    cout << string(80, '-') << "\n";
    cout << setw(45) << right << "EVENT DETAILS REPORT" << "\n";
    cout << string(80, '-') << "\n";

    cout << left << setw(labelWidth) << "Event ID:" << setw(valueWidth) << foundEvent->eventId << "\n";
    cout << left << setw(labelWidth) << "Event Name:" << setw(valueWidth) << foundEvent->eventName << "\n";
    cout << left << setw(labelWidth) << "Host ID:" << setw(valueWidth) << foundEvent->host.userID << "\n";
    cout << left << setw(labelWidth) << "Host Name:" << setw(valueWidth) << foundEvent->host.hostName << "\n";
    cout << left << setw(labelWidth) << "Host Contact:" << setw(valueWidth) << foundEvent->host.hostContact << "\n";
    cout << left << setw(labelWidth) << "Date:" << setw(valueWidth) << foundEvent->date << "\n";
    cout << left << setw(labelWidth) << "Time:" << setw(valueWidth) << (foundEvent->startTime + " - " + foundEvent->endTime) << "\n";
    cout << left << setw(labelWidth) << "Venue:" << setw(valueWidth) << foundEvent->selectedVenue.name << "\n";
    cout << left << setw(labelWidth) << "Status:" << setw(valueWidth) << foundEvent->eventStatus << "\n";

    cout << string(80, '-') << "\n";
    cout << setw(45) << right << "EVENT ISSUES REPORT" << "\n";
    cout << string(80, '-') << "\n";
    cout << left << setw(colWidth1) << "Issue ID" << setw(colWidth2) << "Description" << "\n";
    cout << string(80, '-') << "\n";

    int icount = 0;
    for (const auto& i : issues) {
        if (i.eventID == foundEvent->eventId) {
            cout << left << setw(colWidth1) << i.issueID
                << setw(colWidth2) << i.description << "\n";
            icount++;
        }
    }
    if (icount == 0) cout << "No issues for this event.\n";

    cout << string(80, '-') << "\n";
    cout << setw(46) << right << "EVENT FEEDBACK REPORT" << "\n";
    cout << string(80, '-') << "\n";
    cout << left << setw(colWidth1) << "Feedback ID" << setw(colWidth2) << "Comments" << "\n";
    cout << string(80, '-') << "\n";

    int fcount = 0;
    for (const auto& f : feedback) {
        if (f.eventID == foundEvent->eventId) {
            cout << left << setw(colWidth1) << f.feedbackID
                << setw(colWidth2) << f.comments << "\n";
            fcount++;
        }
    }
    if (fcount == 0) cout << "No feedback for this event.\n";

    cout << string(80, '-') << "\n\n";
}

// =================== Logistics Report  ===================
void logisticsReport(const string& eventId) {

    // read txt file to get data
    ifstream bookingsFile("bookings.txt");
    ifstream paymentFile("payment_logistics.txt");
    ifstream vendorsFile("vendors.txt");

    if (!bookingsFile.is_open() || !paymentFile.is_open() || !vendorsFile.is_open()) {
        cout << "\nERROR: data files for ligistic & vendor not found." << endl;
        return;
    }

    string line;
    bool eventFound = false;
    double venuePrice = 0.0;
    double logisticsTotal = 0.0;
    string eventDate, venueName;

    // Check if event exists in payment file to get venue price
    while (getline(paymentFile, line)) {
        if (line.find("EventID:" + eventId) != string::npos) { // if found
            stringstream ss(line);
            string token;

            while (getline(ss, token, '|')) {
                if (token.find("VenuePrice:") != string::npos) {
                    venuePrice = stod(token.substr(11));
                }
                else if (token.find("LogisticsTotal:") != string::npos) {
                    logisticsTotal = stod(token.substr(15));
                }
                else if (token.find("Date:") != string::npos) {
                    eventDate = token.substr(5);
                }
                else if (token.find("Venue:") != string::npos) {
                    venueName = token.substr(6);
                }
            }
            eventFound = true;
            break;
        }
    }
    paymentFile.close();

    if (!eventFound) {
        cout << "\nERROR: No logistics data found for Event ID: " << eventId << endl;
        return;
    }

    // Read Booking File
    vector<string> equipmentUsed;
    vector<pair<string, string>> vendorsUsed; // serviceType, vendorName
    double equipmentCost = 0;

    while (getline(bookingsFile, line)) {
        if (line.find("EventID:" + eventId) != string::npos) {
            stringstream ss(line);
            string token;

            while (ss >> token) {
                if (token.find("Projector:Yes") != string::npos) {
                    equipmentUsed.push_back("Projector");
                    equipmentCost += 100;
                }
                else if (token.find("SoundSystem:Yes") != string::npos) {
                    equipmentUsed.push_back("Sound System");
                    equipmentCost += 200;
                }
                else if (token.find("Microphone:Yes") != string::npos) {
                    equipmentUsed.push_back("Microphone");
                    equipmentCost += 50;
                }
                else if (token.find("Lighting:Yes") != string::npos) {
                    equipmentUsed.push_back("Lighting");
                    equipmentCost += 150;
                }
                else if (token.find("Vendor:") != string::npos) {
                    size_t vendorStart = token.find("Vendor:");
                    if (vendorStart != string::npos) {
                        string vendorInfo = token.substr(7);
                        size_t parenPos = vendorInfo.find('(');
                        if (parenPos != string::npos) {
                            string vendorName = vendorInfo.substr(0, parenPos);
                            string serviceType = vendorInfo.substr(parenPos + 1);
                            serviceType = serviceType.substr(0, serviceType.size() - 1); // Remove closing )
                            vendorsUsed.push_back({ serviceType, vendorName });
                        }
                    }
                }
            }
            break;
        }
    }
    bookingsFile.close();

    // Calculate vendor cost
    double vendorCost = logisticsTotal - equipmentCost;

    // Display the logistics report
    cout << string(80, '=') << "\n";
    cout << setw(45) << right << "LOGISTICS REPORT - " << eventId << "\n";
    cout << string(80, '=') << "\n";

    cout << left << setw(20) << "Event ID:" << setw(40) << eventId << "\n";
    cout << left << setw(20) << "Date:" << setw(40) << eventDate << "\n";
    cout << left << setw(20) << "Venue:" << setw(40) << venueName << "\n";
    cout << left << setw(20) << "Venue Price:" << "RM " << fixed << setprecision(2) << setw(30) << venuePrice << "\n";

    cout << string(80, '-') << "\n";
    cout << setw(40) << left << "EQUIPMENT DETAILS" << "\n";
    cout << string(80, '-') << "\n";

    cout << left << setw(25) << "Equipment Type" << setw(20) << "Status" << setw(15) << "Cost (RM)" << "\n";
    cout << string(80, '-') << "\n";

    vector<string> allEquipment = { "Projector", "Sound System", "Microphone", "Lighting" };
    for (const auto& equipment : allEquipment) {
        bool found = find(equipmentUsed.begin(), equipmentUsed.end(), equipment) != equipmentUsed.end();
        double cost = 0.0;
        if (equipment == "Projector") cost = 100;
        else if (equipment == "Sound System") cost = 200;
        else if (equipment == "Microphone") cost = 50;
        else if (equipment == "Lighting") cost = 150;

        cout << left << setw(25) << equipment
            << setw(20) << (found ? "Rented" : "Not Rented")
            << "RM " << fixed << setprecision(2) << setw(10) << (found ? cost : 0.0) << "\n";
    }

    cout << string(80, '-') << "\n";
    cout << left << setw(45) << "Total Equipment Cost:" << "RM " << fixed << setprecision(2) << equipmentCost << "\n\n";

    // Vendor services section - MAKE SURE THIS PART IS INCLUDED!
    if (!vendorsUsed.empty()) {
        cout << left << setw(25) << "Vendor Services" << setw(30) << "Vendor Name" << setw(15) << "Cost (RM)" << "\n";
        cout << string(80, '-') << "\n";

        vendorsFile.clear();
        vendorsFile.seekg(0);
        double calculatedVendorCost = 0;

        for (const auto& vendor : vendorsUsed) {
            double vendorPrice = 0;
            string vendorContact;

            // Search for vendor in vendors file
            while (getline(vendorsFile, line)) {
                if (line.find(vendor.second) != string::npos) {
                    stringstream vendorSS(line);
                    int id;
                    string name, service, contact;
                    double price;
                    int rating;
                    vendorSS >> id >> quoted(name) >> quoted(service) >> quoted(contact) >> price >> rating;
                    vendorPrice = price;
                    vendorContact = contact;
                    break;
                }
            }
            vendorsFile.clear();
            vendorsFile.seekg(0);

            calculatedVendorCost += vendorPrice;
            string serviceDisplay = vendor.first;
            serviceDisplay[0] = toupper(serviceDisplay[0]);

            cout << left << setw(25) << serviceDisplay
                << setw(30) << vendor.second
                << "RM " << fixed << setprecision(2) << setw(10) << vendorPrice << "\n";
        }

        cout << string(70, '-') << "\n";
        cout << left << setw(55) << "Total Vendor Services Cost:" << "RM " << fixed << setprecision(2) << calculatedVendorCost << "\n\n";
    }

    // Summary section
    cout << string(80, '-') << "\n";
    cout << setw(40) << left << "COST SUMMARY" << "\n";
    cout << string(80, '-') << "\n";

    cout << left << setw(40) << "Venue Rental:" << "RM " << fixed << setprecision(2) << setw(10) << venuePrice << "\n";
    cout << left << setw(40) << "Equipment Rental:" << "RM " << fixed << setprecision(2) << setw(10) << equipmentCost << "\n";
    cout << left << setw(40) << "Vendor Services:" << "RM " << fixed << setprecision(2) << setw(10) << vendorCost << "\n";
    cout << left << setw(40) << "Total Logistics Cost:" << "RM " << fixed << setprecision(2) << setw(10) << logisticsTotal << "\n";
    cout << left << setw(40) << "Grand Total (Venue + Logistics):" << "RM " << fixed << setprecision(2) << setw(10) << (venuePrice + logisticsTotal) << "\n";

    cout << string(80, '=') << "\n\n";

    bookingsFile.close();
    vendorsFile.close();
}

void logisticsSummaryReport() {
    ifstream bookingsFile("bookings.txt");
    ifstream paymentFile("payment_logistics.txt");

    if (!bookingsFile.is_open() || !paymentFile.is_open()) {
        cout << "Error: Required data files not found." << endl;
        return;
    }

    vector<pair<string, double>> eventLogistics; // eventId, total logistics cost
    vector<pair<string, double>> eventVenueCosts; // eventId, venue cost
    vector<pair<string, string>> eventDetails; // eventId, date

    // Read payment file first
    string line;
    while (getline(paymentFile, line)) {
        stringstream ss(line);
        string token;
        string eventId;
        double venuePrice = 0;
        double logisticsTotal = 0;
        string date;

        while (getline(ss, token, '|')) {
            if (token.find("EventID:") != string::npos) {
                eventId = token.substr(8);
            }
            else if (token.find("VenuePrice:") != string::npos) {
                venuePrice = stod(token.substr(11));
            }
            else if (token.find("LogisticsTotal:") != string::npos) {
                logisticsTotal = stod(token.substr(15));
            }
            else if (token.find("Date:") != string::npos) {
                date = token.substr(5);
            }
        }

        if (!eventId.empty()) {
            eventLogistics.push_back({ eventId, logisticsTotal });
            eventVenueCosts.push_back({ eventId, venuePrice });
            eventDetails.push_back({ eventId, date });
        }
    }
    paymentFile.close();

    if (eventLogistics.empty()) {
        cout << "No logistics data available." << endl;
        return;
    }

    cout << string(100, '=') << "\n";
    cout << setw(60) << right << "LOGISTICS SUMMARY REPORT" << "\n";
    cout << string(100, '=') << "\n";

    cout << left << setw(12) << "Event ID" << setw(12) << "Date"
        << setw(25) << "Venue"
        << setw(12) << "Equipment" << setw(12) << "Vendors"
        << setw(15) << "Total Logistics" << setw(15) << "Grand Total" << "\n";
    cout << string(100, '-') << "\n";

    double totalEquipment = 0;
    double totalVendors = 0;
    double totalLogistics = 0;
    double grandTotal = 0;

    for (const auto& event : eventLogistics) {
        string eventId = event.first;
        double logisticsCost = event.second;

        // Find venue cost for this event
        double venueCost = 0;
        for (const auto& venue : eventVenueCosts) {
            if (venue.first == eventId) {
                venueCost = venue.second;
                break;
            }
        }

        // Find date for this event
        string date;
        for (const auto& detail : eventDetails) {
            if (detail.first == eventId) {
                date = detail.second;
                break;
            }
        }

        // Parse equipment cost from bookings file
        double equipmentCost = 0;
        bookingsFile.clear();
        bookingsFile.seekg(0);
        while (getline(bookingsFile, line)) {
            if (line.find("EventID:" + eventId) != string::npos) {
                stringstream ss(line);
                string token;

                while (ss >> token) {
                    if (token.find("Projector:Yes") != string::npos) equipmentCost += 100;
                    else if (token.find("SoundSystem:Yes") != string::npos) equipmentCost += 200;
                    else if (token.find("Microphone:Yes") != string::npos) equipmentCost += 50;
                    else if (token.find("Lighting:Yes") != string::npos) equipmentCost += 150;
                }
                break;
            }
        }

        double vendorCost = logisticsCost - equipmentCost;
        string venueName = "Unknown";

        // Get venue name from bookings file
        bookingsFile.clear();
        bookingsFile.seekg(0);
        while (getline(bookingsFile, line)) {
            if (line.find("EventID:" + eventId) != string::npos) {
                size_t venuePos = line.find("Venue:\"");
                if (venuePos != string::npos) {
                    size_t endQuotePos = line.find('"', venuePos + 7);
                    venueName = line.substr(venuePos + 7, endQuotePos - venuePos - 7);
                }
                break;
            }
        }

        cout << left << setw(12) << eventId
            << setw(12) << date
            << setw(25) << (venueName.length() > 24 ? venueName.substr(0, 24) + "." : venueName)
            << "RM " << fixed << setprecision(2) << setw(9) << equipmentCost
            << "RM " << fixed << setprecision(2) << setw(9) << vendorCost
            << "RM " << fixed << setprecision(2) << setw(12) << logisticsCost
            << "RM " << fixed << setprecision(2) << setw(12) << (venueCost + logisticsCost) << "\n";

        totalEquipment += equipmentCost;
        totalVendors += vendorCost;
        totalLogistics += logisticsCost;
        grandTotal += (venueCost + logisticsCost);
    }

    cout << string(100, '-') << "\n";
    cout << left << setw(49) << "TOTALS:"
        << "RM " << fixed << setprecision(2) << setw(9) << totalEquipment
        << "RM " << fixed << setprecision(2) << setw(9) << totalVendors
        << "RM " << fixed << setprecision(2) << setw(12) << totalLogistics
        << "RM " << fixed << setprecision(2) << setw(12) << grandTotal << "\n";

    cout << string(100, '=') << "\n\n";

    // Statistics
    cout << "STATISTICS:\n";
    cout << string(40, '-') << "\n";
    cout << left << setw(30) << "Total Events:" << eventLogistics.size() << "\n";
    cout << left << setw(30) << "Average Equipment Cost:" << "RM " << fixed << setprecision(2) << (totalEquipment / eventLogistics.size()) << "\n";
    cout << left << setw(30) << "Average Vendor Cost:" << "RM " << fixed << setprecision(2) << (totalVendors / eventLogistics.size()) << "\n";
    cout << left << setw(30) << "Average Logistics Cost:" << "RM " << fixed << setprecision(2) << (totalLogistics / eventLogistics.size()) << "\n";
    cout << string(40, '-') << "\n\n";

    bookingsFile.close();
}

// =================== Gift Registration Report ===================
void GiftRegistrationReport(const string& eventId, const vector<RegisteredGift>& regGifts) {
    const int col1 = 25; // Gift Name
    const int col2 = 15; // Type
    const int col3 = 15; // Source
    const int col4 = 20; // Price

    cout << string(80, '-') << "\n";
    cout << setw(45) << right << "GIFT REGISTRATION REPORT" << "\n";
    cout << string(80, '-') << "\n";

    // Header
    cout << left << setw(col1) << "Gift Name" << setw(col2) << "Type" << setw(col3) << "Source" << setw(col4) << "Price" << "\n";
    cout << string(80, '-') << "\n";

    bool found = false;
    for (const auto& rg : regGifts) {
        if (rg.eventID == eventId) {
            cout << left << setw(col1) << rg.gift.name << setw(col2) << (rg.gift.type.empty() ? "-" : rg.gift.type) << setw(col3) << (rg.source == "SelfPrepared" ? "Self-Prepared" : rg.source);

            if (rg.gift.price > 0)
                cout << setw(col4) << ("RM " + to_string(rg.gift.price));
            else
                cout << setw(col4) << "[Self-Prepared Gift]";

            cout << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No gifts registered for this event." << endl;
    }

    cout << string(80, '-') << "\n";
}

// =================== Display Report Menu ===================
void displayReportMenu(vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedback, UserRole role, const string& userID, const vector<Venue>& venueList) {
    int reportChoice;

    while (true) {
        clearScreen();
        cout << "------------------------------------" << endl;
        cout << "      Baby Shower Event Report      " << endl;
        cout << "------------------------------------" << endl;
        cout << "1. Individual Event Report" << endl;
        cout << "2. Overview Event Report" << endl;
        cout << "0. Exit" << endl;

        cout << "\nEnter index number to choose: ";
        if (!(cin >> reportChoice)) {
            cout << "Invalid input: Please enter a number only." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            pause();
            continue;
        }

        switch (reportChoice) {
        case 1:
            clearScreen();
            individualReport(events, issues, feedback, venueList);
            break;
        case 2:
            clearScreen();
            overviewReport(events, issues, feedback, role, userID);
            break;
        case 0:
            return;
        default:
            cout << "ERROR: only accept input in range 0 - 2." << endl;
            pause();
        }
    }
}


// NOT USING
void bookingReport(const EventSchedule* foundEvent, const vector<Venue>& venueList) {
    if (!foundEvent) return;

    auto it = find_if(venueList.begin(), venueList.end(), [foundEvent](const Venue& v) {
        return v.name == foundEvent->selectedVenue.name;
        });

    if (it == venueList.end()) {
        cout << "ERROR: Venue not found for this event." << endl;
        return;
    }

    cout << string(80, '-') << "\n";
    cout << setw(50) << right << "BOOKING REPORT" << "\n";
    cout << string(80, '-') << "\n";

    cout << left << setw(20) << "Event Name:" << setw(40) << foundEvent->eventName << "\n";
    cout << left << setw(20) << "Event ID:" << setw(40) << foundEvent->eventId << "\n";
    cout << left << setw(20) << "Venue:" << setw(40) << (it->name + " (" + it->location + ")") << "\n";
    cout << left << setw(20) << "Capacity:" << setw(40) << it->capacity << "\n";
    cout << left << setw(20) << "Venue Price:" << "RM " << fixed << setprecision(2) << it->venuePrice << "\n";

    cout << string(80, '-') << "\n\n";
}