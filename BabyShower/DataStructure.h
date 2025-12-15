#pragma once
#include <string>
#include <vector>
#include <set>

using namespace std;

enum UserRole { STAFF, GUEST, HOST };

struct Venue {
    int venueID;
    string name;
    string location;
    int capacity;
    int venuePrice;
    vector<string> availableDates;
};

struct Vendor {
    int vendorID;
    string name;
    string serviceType; // "catering", "decoration", "photography", "transport", "equipment"
    string contactInfo;
    double basePrice;
    vector<string> availableDates;
    int rating; // 1-5 stars
};

struct ServiceRequest {
    string serviceType;
    bool required;
    double budgetLimit;
    int selectedVendorID;
    double finalCost;
};

struct Logistics {
    string seatingArrangement;
    bool projector;
    bool soundSystem;
    bool microphone;
    bool lighting;
    bool catering;
    bool photographer;
    bool decoration;
    bool transport;
    double totalCost = 0.0;
    // New vendor coordination fields
    vector<ServiceRequest> vendorServices;
};

struct Issue {
    string issueID;
    string eventID;
    string reportedBy; //Future develop/ either string ID or name
    string description;
};

struct Feedback {
    string feedbackID;
    string eventID;
    string contact; //Or name 
    string comments;
};

struct Host {
    string userID, hostName, hostContact, username;
};

struct Participant {
    string name, contact;
    vector<string> meal;
    set<string> allergyDetails;
    bool isAttend;
    Participant() : name(""), contact(""), isAttend(false) {}
};

struct Registration {
    string eventID;
    string userID;
    int pax;
    vector<string> name;
    vector<Participant> participants;
};

struct EventSchedule {
    string eventId;
    string eventName;
    string date;
    string startTime;
    string endTime;
    Venue selectedVenue;
    Logistics logistics;
    vector<Vendor> assignedVendors;

    // host details
    Host host;

    // monitoring details
    string eventStatus;                  // Pending, Ongoing, Completed
    vector<Issue> issues;                // monitoring issues
    vector<Feedback> feedbacks;          // feedback linked to event
    vector<Registration> registrations;  // guests registered
};