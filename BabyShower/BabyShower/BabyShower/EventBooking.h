#pragma once
#include <string>
#include <vector>
#include <fstream>  
#include "Utils.h"
#include "DataStructure.h"
using namespace std;

void loadVendorsFromFile(const string& filename, vector<Vendor>& vendorList);
void loadVenuesFromFile(const string& filename, vector<Venue>& venueList);
void generateVendorReport(const EventSchedule& event);
void saveBookingToFile(const EventSchedule& event);
string generateNextId(const string& filename, char prefix);
void saveHostToFile(const EventSchedule& event);
void saveEventToFile(const EventSchedule& event);
void displayVendorsInBudget(const string& serviceType, double budget, vector<Vendor>& vendorList);

// Simplified function to find vendors within budget
vector<Vendor> findVendorsInBudget(const string& serviceType, double budget, vector<Vendor>& vendorList);

// Enhanced vendor coordination function with proper validation
void vendorCoordination(EventSchedule& event, vector<Vendor>& vendorList);

// Updated vendor report without checklist
void generateVendorReport(const EventSchedule& event);

void equipment(Logistics& logistics);
// Booking flow
void eventBooking(vector<Venue> venueList, vector<Vendor> vendorList, vector<Registration>& regs);

// Enhanced function to view vendor directory with better formatting
void viewVendorDirectory(vector<Vendor> vendorList);

void mainMenu(vector<Venue> venueList, vector<Vendor> vendorList, vector<Registration>& regs);