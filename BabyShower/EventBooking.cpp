#include "EventBooking.h"
#include "Utils.h"
#include "Payment.h"
#include "EventRegistration.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <fstream>
using namespace std;

string findHostIdByNameAndContact(const string& hostName, const string& hostContact) {
    ifstream file("hosts.txt");
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string hostId, name, contact;
        getline(ss, hostId, '|');
        getline(ss, name, '|');
        getline(ss, contact, '|');
        if (name == hostName && contact == hostContact) {
            file.close();
            return hostId;
        }
    }
    file.close();
    return "";
}

void loadVendorsFromFile(const string& filename, vector<Vendor>& vendorList) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << endl;
        cout << "Please make sure vendors.txt exists in the same directory." << endl;
        return;
    }

    vendorList.clear();
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        int id, rating;
        string name, serviceType, contact, activeStr;
        double price;

        try {
            // Read the basic vendor information
            ss >> id;
            ss >> quoted(name);
            ss >> quoted(serviceType);
            ss >> quoted(contact);
            ss >> price >> rating;
            ss >> quoted(activeStr);

            // Read all available dates
            vector<string> dates;
            string date;
            while (ss >> date) {
                dates.push_back(date);
            }

            vendorList.push_back({ id, name, serviceType, contact, price, dates, rating });

        }
        catch (const exception& e) {
            cout << "Error reading vendor data from line: " << line << endl;
            continue;
        }
    }
    file.close();

    if (vendorList.empty()) {
        cout << "Warning: No valid vendor data found in file." << endl;
    }
}

void loadVenuesFromFile(const string& filename, vector<Venue>& venueList) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file: " << filename << endl;
        return;
    }
    venueList.clear();
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        int id, capacity, venuePrice;
        string name, address;
        ss >> id;
        ss >> quoted(name);
        ss >> quoted(address);
        ss >> capacity;
        ss >> venuePrice;
        vector<string> dates;
        string date;
        while (ss >> date) {
            dates.push_back(date);
        }
        venueList.push_back({ id, name, address, capacity, venuePrice, dates });
    }
    file.close();
}

string generateNextId(const string& filename, char prefix) {
    ifstream file(filename);
    int maxNum = 0;
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            size_t sep = line.find('|');
            string idToken = sep == string::npos ? line : line.substr(0, sep);
            if (idToken.size() >= 2 && idToken[0] == prefix) {
                try {
                    int num = stoi(idToken.substr(1));
                    if (num > maxNum) maxNum = num;
                }
                catch (...) {
                    // ignore malformed
                }
            }
        }
        file.close();
    }
    int nextNum = maxNum + 1;
    stringstream ss;
    ss << prefix << setw(3) << setfill('0') << nextNum;
    return ss.str();
}

void saveBookingToFile(const EventSchedule& event) {
    ofstream file("bookings.txt", ios::app);
    if (file.is_open()) {
        file << event.date << " " << event.selectedVenue.venueID
            << " Projector:" << (event.logistics.projector ? "Yes" : "No")
            << " SoundSystem:" << (event.logistics.soundSystem ? "Yes" : "No")
            << " Microphone:" << (event.logistics.microphone ? "Yes" : "No")
            << " Lighting:" << (event.logistics.lighting ? "Yes" : "No")
            << " Catering:" << (event.logistics.catering ? "Yes" : "No")
            << " Photographer:" << (event.logistics.photographer ? "Yes" : "No")
            << " Decoration:" << (event.logistics.decoration ? "Yes" : "No")
            << " Transport:" << (event.logistics.transport ? "Yes" : "No")
            << " TotalCost:RM" << event.logistics.totalCost
            << " EventID:" << event.eventId
            << " HostName:" << event.host.hostName
            << " HostContact:" << event.host.hostContact
            << " Venue:\"" << event.selectedVenue.name << "\"";

        // Save vendor information
        for (const auto& vendor : event.assignedVendors) {
            file << " Vendor:" << vendor.name << "(" << vendor.serviceType << ")";
        }
        file << endl;
        file.close();
    }

    // Save detailed vendor coordination info
    ofstream vendorFile("vendor_assignments.txt", ios::app);
    if (vendorFile.is_open()) {
        vendorFile << "=== EVENT: " << event.date << " at " << event.selectedVenue.name << " ===" << endl;
        for (const auto& vendor : event.assignedVendors) {
            vendorFile << vendor.serviceType << "," << vendor.name << ","
                << vendor.contactInfo << "," << vendor.basePrice << endl;
        }
        vendorFile << "TOTAL: RM" << (event.selectedVenue.venuePrice + event.logistics.totalCost) << endl;
        vendorFile << "---" << endl;
        vendorFile.close();
    }
}

void saveHostToFile(const EventSchedule& event) {
    ofstream file("hosts.txt", ios::app);
    if (!file.is_open()) return;
    // contacthostID|hostName|hostContact|eventID
    file << event.host.userID << "|" << event.host.hostName << "|" << event.host.hostContact << "\n";
    file.close();
}

void saveEventToFile(const EventSchedule& event) {
    ofstream file("events.txt", ios::app);
    if (!file.is_open()) return;
    // eventID|eventName|userID|hostName|hostContact|eventDate|startTime|endTime|venue|Pending
    file << event.eventId << "|"
        << event.eventName << "|"
        << event.host.userID << "|"
        << event.host.hostName << "|"
        << event.host.hostContact << "|"
        << event.date << "|"
        << event.startTime << "|"
        << event.endTime << "|"
        << '"' << event.selectedVenue.name << '"' << "|"
        << "Pending" << "\n";
    file.close();
}

bool isValidDateFormat(const string& date) {
    regex datePattern(R"(^\d{4}-\d{2}-\d{2}$)");
    return regex_match(date, datePattern);
}

// Simplified function to display vendors within budget
void displayVendorsInBudget(const string& serviceType, double budget, vector<Vendor>& vendorList) {
    cout << "\n--- " << serviceType << " Vendors within RM" << budget << " budget ---" << endl;
    cout << left << setw(5) << "ID" << setw(25) << "Name" << setw(15) << "Price (RM)"
        << setw(10) << "Rating" << setw(25) << "Contact" << endl;
    cout << "-------------------------------------------------------------------------------------" << endl;

    bool found = false;
    for (const auto& vendor : vendorList) {
        if (vendor.serviceType == serviceType && vendor.basePrice <= budget) {
            cout << left << setw(5) << vendor.vendorID
                << setw(25) << vendor.name
                << setw(15) << vendor.basePrice
                << setw(10) << (to_string(vendor.rating) + "/5")
                << setw(25) << vendor.contactInfo << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No vendors available within your budget for " << serviceType << endl;
    }
}

// Simplified function to find vendors within budget
vector<Vendor> findVendorsInBudget(const string& serviceType, double budget, vector<Vendor>& vendorList) {
    vector<Vendor> availableVendors;

    for (const auto& vendor : vendorList) {
        if (vendor.serviceType == serviceType && vendor.basePrice <= budget) {
            availableVendors.push_back(vendor);
        }
    }

    // Sort by rating (highest first), then by price (lowest first)
    sort(availableVendors.begin(), availableVendors.end(),
        [](const Vendor& a, const Vendor& b) {
            if (a.rating != b.rating) return a.rating > b.rating;
            return a.basePrice < b.basePrice;
        });

    return availableVendors;
}

// Enhanced vendor coordination function with proper validation
void vendorCoordination(EventSchedule& event, vector<Vendor>& vendorList) {
    cout << "\n=== VENDOR COORDINATION ===\n";
    char useVendors = getValidYesNoInput("Would you like to use professional vendor coordination? (y/n): ");

    if (useVendors != 'y') {
        return;
    }

    clearScreen();

    vector<string> serviceTypes = { "catering", "decoration", "photography", "transport" };
    double vendorTotalCost = 0.0;

    for (const string& serviceType : serviceTypes) {
        string serviceDisplay = serviceType;
        serviceDisplay[0] = toupper(serviceDisplay[0]); // Capitalize

        cout << "\n--- " << serviceDisplay << " Service ---" << endl;
        char needService = getValidYesNoInput("Do you need " + serviceType + " service? (y/n): ");

        if (needService == 'y') {
            double budgetLimit = getValidDoubleInput("Enter budget limit for " + serviceType + " (RM): ", 1.0);

            // Display vendors within budget
            displayVendorsInBudget(serviceType, budgetLimit, vendorList);

            // Find vendors within budget
            vector<Vendor> availableVendors = findVendorsInBudget(serviceType, budgetLimit, vendorList);

            if (availableVendors.empty()) {
                cout << "No vendors available within your budget of RM" << budgetLimit << " for " << serviceType << endl;
                continue;
            }

            cout << "\nTop recommended vendors:" << endl;
            for (size_t i = 0; i < min(availableVendors.size(), (size_t)3); i++) {
                cout << i + 1 << ". " << availableVendors[i].name
                    << " - RM" << availableVendors[i].basePrice
                    << " (Rating: " << availableVendors[i].rating << "/5)" << endl;
            }

            int vendorChoice = getValidIntegerInput("\nSelect vendor (enter vendor ID or 0 to skip): ", 0, 9999);

            if (vendorChoice != 0) {
                bool validChoice = false;
                for (const auto& vendor : availableVendors) {
                    if (vendor.vendorID == vendorChoice) {
                        event.assignedVendors.push_back(vendor);
                        vendorTotalCost += vendor.basePrice;
                        validChoice = true;
                        cout << "Vendor " << vendor.name << " assigned for " << serviceType << endl;

                        // Update corresponding logistics field
                        if (serviceType == "catering") event.logistics.catering = true;
                        else if (serviceType == "decoration") event.logistics.decoration = true;
                        else if (serviceType == "photography") event.logistics.photographer = true;
                        else if (serviceType == "transport") event.logistics.transport = true;

                        break;
                    }
                }
                if (!validChoice) {
                    cout << "Invalid vendor selection for " << serviceType << endl;
                }
            }
        }
    }

    event.logistics.totalCost += vendorTotalCost;
    cout << "\nVendor Coordination Cost: RM " << vendorTotalCost << endl;
}

// Updated vendor 
// without checklist
void generateVendorReport(const EventSchedule& event) {
    cout << "\n======== CHECKOUT ========" << endl;
    cout << "Event Date: " << event.date << endl;
    cout << "Venue: " << event.selectedVenue.name << " (RM " << event.selectedVenue.venuePrice << ")" << endl;
    cout << "================================================" << endl;

    if (event.assignedVendors.empty()) {
        cout << "No vendors assigned for this event." << endl;
        return;
    }

    cout << left << setw(25) << "Vendor Name" << setw(15) << "Service Type"
        << setw(15) << "Cost (RM)" << setw(10) << "Rating" << setw(25) << "Contact" << endl;
    cout << "----------------------------------------------------------------------------------------" << endl;

    double totalVendorCost = 0.0;
    for (const auto& vendor : event.assignedVendors) {
        cout << left << setw(25) << vendor.name
            << setw(15) << vendor.serviceType
            << setw(15) << vendor.basePrice
            << setw(10) << (to_string(vendor.rating) + "/5")
            << setw(25) << vendor.contactInfo << endl;
        totalVendorCost += vendor.basePrice;
    }

    cout << "----------------------------------------------------------------------------------------" << endl;
    cout << "Vendor Services Total: RM " << totalVendorCost << endl;
    cout << "Equipment & Other Services: RM " << (event.logistics.totalCost - totalVendorCost) << endl;
    cout << "Venue Cost: RM " << event.selectedVenue.venuePrice << endl;
    cout << "GRAND TOTAL: RM " << (event.selectedVenue.venuePrice + event.logistics.totalCost) << endl;
    cout << "================================================" << endl;
}

void equipment(Logistics& logistics) {
    logistics.totalCost = 0.0;
    logistics.projector = (getValidYesNoInput("Projector (RM100) (y/n): ") == 'y');
    if (logistics.projector) logistics.totalCost += 100;
    logistics.soundSystem = (getValidYesNoInput("Sound System (RM200) (y/n): ") == 'y');
    if (logistics.soundSystem) logistics.totalCost += 200;
    logistics.microphone = (getValidYesNoInput("Microphone (RM50) (y/n): ") == 'y');
    if (logistics.microphone) logistics.totalCost += 50;
    logistics.lighting = (getValidYesNoInput("Lighting (RM150) (y/n): ") == 'y');
    if (logistics.lighting) logistics.totalCost += 150;

    // Note: catering, photographer, decoration, transport will be handled by vendor coordination
    cout << "\nEquipment Cost: RM " << logistics.totalCost << endl;
}

// checkout and receipt moved to Payment.cpp

void eventBooking(vector<Venue> venueList, vector<Vendor> vendorList, vector<Registration>& regs) {
    EventSchedule event;
    cout << "--------------------------------------------------------------------------------------------------------------" << endl;
    cout << left << setw(15) << "VenueID" << setw(35) << "Name" << setw(37) << "Location" << setw(15) << "Capacity" << "Price" << endl;
    cout << "--------------------------------------------------------------------------------------------------------------" << endl;
    for (size_t i = 0; i < venueList.size(); i++) {
        cout << left << setw(15) << venueList[i].venueID << setw(35) << venueList[i].name
            << setw(37) << venueList[i].location << setw(15) << venueList[i].capacity << venueList[i].venuePrice << endl;
    }

    // Get valid venue ID with proper validation
    int venueId;
    while (true) {
        venueId = getValidIntegerInput("\nChoose a venue by entering the venue ID: ", 1);
        if (isValidVenueID(venueId, venueList)) {
            for (const auto& venue : venueList) {
                if (venue.venueID == venueId) {
                    clearScreen();
                    cout << "\nAvailable Dates for \"" << venue.name << "\":" << endl;
                    bool hasAvailable = false;
                    for (const auto& date : venue.availableDates) {
                        if (!isVenueBooked(date, venueId)) {
                            cout << "- " << date << endl;
                            hasAvailable = true;
                        }
                    }
                    if (!hasAvailable) {
                        cout << "No dates available for this venue." << endl;
                        return;
                    }
                    event.selectedVenue = venue;
                    break;
                }
            }
            break;
        }
        else {
            cout << "Invalid venue ID, please try again.\n";
        }
    }

    // Get valid date with proper validation
    while (true) {
        event.date = getValidDateInput("Choose a date for the event (format: YYYY-MM-DD): ");

        if (isVenueBooked(event.date, venueId)) {
            cout << "This venue is already booked on " << event.date << ". Choose another date.\n";
            continue;
        }

        // Check if the date is in the venue's available dates
        bool dateAvailable = false;
        for (const auto& availableDate : event.selectedVenue.availableDates) {
            if (availableDate == event.date) {
                dateAvailable = true;
                break;
            }
        }

        if (!dateAvailable) {
            cout << "This date is not available for the selected venue. Please choose from the available dates.\n";
            continue;
        }

        break;
    }

    // Collect event details
    cout << "\nEnter event name: ";
    getline(cin, event.eventName);
    if (event.eventName.empty()) {
        cout << "Event name cannot be empty. Please enter again: ";
        getline(cin, event.eventName);
    }

    cout << "Enter start time (HH:MM): ";
    getline(cin, event.startTime);
    cout << "Enter end time (HH:MM): ";
    getline(cin, event.endTime);

    // Ask if user is host or staff
    char userRole = getValidYesNoInput("Are you registering as the host? (y/n): ");
    bool isHost = (userRole == 'y');

    // Collect host details
    cout << "Enter host name: ";
    getline(cin, event.host.hostName);
    cout << "Enter host contact (e.g., 012-3456789): ";
    getline(cin, event.host.hostContact);

    // Generate or assign host ID
    if (isHost) {
        // If user is the host, check if they exist in hosts.txt
        string existingHostId = findHostIdByNameAndContact(event.host.hostName, event.host.hostContact);
        if (!existingHostId.empty()) {
            // Host exists, use their ID
            event.host.userID = existingHostId;
            cout << "Existing host found. Using Host ID: " << event.host.userID << endl;
        }
        else {
            // Host doesn't exist, generate new ID
            event.host.userID = generateNextId("hosts.txt", 'H');
            cout << "New host registered with Host ID: " << event.host.userID << endl;
        }
    }
    else {
        // If user is staff, check if host exists
        string existingHostId = findHostIdByNameAndContact(event.host.hostName, event.host.hostContact);
        if (!existingHostId.empty()) {
            // Host exists, use their ID
            event.host.userID = existingHostId;
            cout << "Existing host found. Using Host ID: " << event.host.userID << endl;
        }
        else {
            // Host doesn't exist, generate new ID
            event.host.userID = generateNextId("hosts.txt", 'H');
            cout << "New host registered with Host ID: " << event.host.userID << endl;
        }
    }

    // Generate event ID
    event.eventId = generateNextId("events.txt", 'E');

    // Equipment selection
    equipment(event.logistics);

    // Vendor coordination
    vendorCoordination(event, vendorList);

    // Generate vendor report
    generateVendorReport(event);

    // Checkout with cancel option
    bool paymentSuccessful = checkout(event);

    if (paymentSuccessful) {
        // Only save booking if payment was successful
        saveBookingToFile(event);
        saveHostToFile(event);
        saveEventToFile(event);
        cout << "\nBooking confirmed for Venue " << venueId << " on " << event.date << "!\n";
        cout << "Vendor coordination completed successfully!" << endl;
    }
    else {
        cout << "\nReturning to main menu..." << endl;
    }
    pause();
}
// Enhanced function to view vendor directory with better formatting
void viewVendorDirectory(const vector<Vendor> vendorList) {
    cout << "\n=== VENDOR DIRECTORY ===" << endl;

    vector<string> serviceTypes = { "catering", "decoration", "photography", "transport", "equipment" };

    for (const string& serviceType : serviceTypes) {
        string displayType = serviceType;
        displayType[0] = toupper(displayType[0]); // Capitalize first letter

        cout << "\n--- " << displayType << " Vendors ---" << endl;
        cout << left << setw(5) << "ID" << setw(25) << "Name" << setw(15) << "Price (RM)"
            << setw(10) << "Rating" << setw(35) << "Contact" << endl;
        cout << "------------------------------------------------------------------------------------------------" << endl;

        bool found = false;
        int count = 0;
        for (const auto& vendor : vendorList) {
            if (vendor.serviceType == serviceType) {
                cout << left << setw(5) << vendor.vendorID
                    << setw(25) << vendor.name.substr(0, 24) // Truncate if too long
                    << setw(15) << vendor.basePrice
                    << setw(10) << (to_string(vendor.rating) + "/5")
                    << setw(35) << vendor.contactInfo.substr(0, 34) << endl;
                found = true;
                count++;
            }
        }

        if (!found) {
            cout << "No active vendors available for " << serviceType << endl;
        }
        else {
            cout << "Total " << displayType << " vendors: " << count << endl;
        }
    }

    cout << "\nTotal vendors in system: " << vendorList.size() << endl;
    pause();
}

void mainMenu(vector<Venue> venueList, vector<Vendor> vendorList, vector<Registration>& regs) {
    while (true) {

        clearScreen();
        cout << "========== EVENT BOOKING ==========" << endl;
        cout << "1. Book New Event" << endl;
        cout << "2. View Vendor Directory" << endl;
        cout << "3. Exit" << endl;

        int choice = getValidIntegerInput("Select an option: ", 1, 3);

        switch (choice) {
        case 1:
            clearScreen();
            eventBooking(venueList, vendorList, regs);
            break;
        case 2:
            clearScreen();
            viewVendorDirectory(vendorList);
            break;
        case 3:
            cout << "Thank you for using our Event Booking System!" << endl;
            return;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    }
}