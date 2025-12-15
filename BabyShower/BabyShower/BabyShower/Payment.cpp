#include "Payment.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

void printReceipt(const EventSchedule& event) {
    cout << "\n============================================================" << endl;
    cout << "                     EVENT RECEIPT" << endl;
    cout << "============================================================" << endl;
    cout << left << setw(18) << "Event ID:" << event.eventId << endl;
    cout << left << setw(18) << "Event Name:" << event.eventName << endl;
    cout << left << setw(18) << "Date:" << event.date << endl;
    cout << left << setw(18) << "Time:" << event.startTime << " - " << event.endTime << endl;
    cout << left << setw(18) << "Venue:" << event.selectedVenue.name << endl;
    cout << left << setw(18) << "Venue Price:" << "RM " << event.selectedVenue.venuePrice << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << left << setw(18) << "Host ID:" << event.host.userID << endl;
    cout << left << setw(18) << "Host Name:" << event.host.hostName << endl;
    cout << left << setw(18) << "Host Contact:" << event.host.hostContact << endl;
    cout << "------------------------------------------------------------" << endl;

    cout << "EQUIPMENT & LOGISTICS" << endl;
    double vendorCost = 0.0;
    if (event.logistics.projector) cout << "  - Projector" << setw(28) << setfill(' ') << "" << "RM100" << endl;
    if (event.logistics.soundSystem) cout << "  - Sound System" << setw(24) << setfill(' ') << "" << "RM200" << endl;
    if (event.logistics.microphone) cout << "  - Microphone" << setw(26) << setfill(' ') << "" << "RM50" << endl;
    if (event.logistics.lighting) cout << "  - Lighting" << setw(28) << setfill(' ') << "" << "RM150" << endl;

    cout << "\nVENDOR SERVICES" << endl;
    for (const auto& vendor : event.assignedVendors) {
        cout << "  - " << setw(14) << left << vendor.serviceType << " "
            << setw(28) << left << vendor.name
            << "RM" << vendor.basePrice << endl;
        vendorCost += vendor.basePrice;
    }

    cout << "------------------------------------------------------------" << endl;
    cout << left << setw(35) << "Venue Cost:" << "RM " << event.selectedVenue.venuePrice << endl;
    cout << left << setw(35) << "Vendor Services:" << "RM " << vendorCost << endl;
    cout << left << setw(35) << "Equipment & Logistics:" << "RM " << (event.logistics.totalCost - vendorCost) << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << left << setw(35) << "GRAND TOTAL:" << "RM " << (event.selectedVenue.venuePrice + event.logistics.totalCost) << endl;
    cout << "============================================================\n" << endl;
}

bool checkout(EventSchedule& event) {
    double totalAmount = event.selectedVenue.venuePrice + event.logistics.totalCost;

    cout << "\n=========================" << endl;
    cout << "Your total amount is: RM " << totalAmount << endl;
    cout << "\nSelect an option:" << endl;
    cout << "1. Proceed with Payment" << endl;
    cout << "2. Cancel Booking" << endl;

    int mainChoice = getValidIntegerInput("Enter choice (1-2): ", 1, 2);

    if (mainChoice == 2) {
        char confirmCancel = getValidYesNoInput("\nAre you sure you want to cancel this booking? (y/n): ");
        if (confirmCancel == 'y') {
            cout << "\n=== BOOKING CANCELLED ===" << endl;
            cout << "Your booking has been cancelled successfully." << endl;
            cout << "No charges have been made to your account." << endl;
            cout << "Thank you for considering our event booking service!" << endl;
            return false;
        } else {
            cout << "\nReturning to checkout...\n" << endl;
            return checkout(event);
        }
    }

    cout << "\nSelect payment method:" << endl;
    cout << "1. Credit Card" << endl;
    cout << "2. Online Banking" << endl;
    cout << "3. E-Wallet" << endl;
    cout << "4. Cancel Payment" << endl;

    int choice = getValidIntegerInput("Enter choice (1-4): ", 1, 4);

    if (choice == 4) {
        cout << "\nPayment cancelled. Returning to checkout options...\n" << endl;
        return checkout(event);
    }

    string paymentMethod;
    switch (choice) {
    case 1: paymentMethod = "Credit Card"; break;
    case 2: paymentMethod = "Online Banking"; break;
    case 3: paymentMethod = "E-Wallet"; break;
    }

    cout << "\n=== PAYMENT CONFIRMATION ===" << endl;
    cout << "Payment Method: " << paymentMethod << endl;
    cout << "Total Amount: RM " << totalAmount << endl;
    char finalConfirm = getValidYesNoInput("Confirm payment? (y/n): ");

    if (finalConfirm != 'y') {
        cout << "\nPayment cancelled. Returning to checkout options...\n" << endl;
        return checkout(event);
    }

    cout << "\nProcessing payment via " << paymentMethod << "..." << endl;
    cout << "Payment successful! Thank you.\n" << endl;

    // Print receipt
    printReceipt(event);

    // Save to receipts.txt
    ofstream receiptFile("receipts.txt", ios::app);
    if (receiptFile.is_open()) {
        receiptFile << "============================================================" << endl;
        receiptFile << "                     EVENT RECEIPT" << endl;
        receiptFile << "============================================================" << endl;
        receiptFile << "Event ID: " << event.eventId << endl;
        receiptFile << "Event Name: " << event.eventName << endl;
        receiptFile << "Date: " << event.date << endl;
        receiptFile << "Time: " << event.startTime << " - " << event.endTime << endl;
        receiptFile << "Venue: " << event.selectedVenue.name << " (RM " << event.selectedVenue.venuePrice << ")" << endl;
        receiptFile << "------------------------------------------------------------" << endl;
        receiptFile << "Host ID: " << event.host.userID << endl;
        receiptFile << "Host Name: " << event.host.hostName << endl;
        receiptFile << "Host Contact: " << event.host.hostContact << endl;
        receiptFile << "------------------------------------------------------------" << endl;
        double vendorCost = 0.0;
        for (const auto& vendor : event.assignedVendors) vendorCost += vendor.basePrice;
        receiptFile << "Venue Cost: RM " << event.selectedVenue.venuePrice << endl;
        receiptFile << "Vendor Services: RM " << vendorCost << endl;
        receiptFile << "Equipment & Logistics: RM " << (event.logistics.totalCost - vendorCost) << endl;
        receiptFile << "------------------------------------------------------------" << endl;
        receiptFile << "Total Paid: RM " << totalAmount << endl;
        receiptFile << "Payment Method: " << paymentMethod << endl;
        receiptFile << "============================================================" << endl;
        receiptFile.close();
    }

    // Write payment logistics details to file
    ofstream paylog("payment_logistics.txt", ios::app);
    if (paylog.is_open()) {
        paylog << "EventID:" << event.eventId
               << "|Date:" << event.date
               << "|Venue:" << event.selectedVenue.name
               << "|VenuePrice:" << event.selectedVenue.venuePrice
               << "|LogisticsTotal:" << event.logistics.totalCost
               << "|TotalPaid:" << totalAmount
               << "|Method:" << paymentMethod
               << "\n";
        paylog.close();
    }

    return true;
}


