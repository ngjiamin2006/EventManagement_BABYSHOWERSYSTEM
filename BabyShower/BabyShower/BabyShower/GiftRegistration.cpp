#include "GiftRegistration.h"
#include "EventRegistration.h"
#include "Utils.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;
// ------------------- VECTOR storing --------------------------------------------------------------
vector<Gift> loadGifts() {
    vector<Gift> gifts = {
        {"Baby Stroller", "Neutral", "Furniture", 500},
        {"Baby Crib", "Neutral", "Furniture", 350},
        {"High Chair", "Neutral", "Furniture", 280},
        {"Car Seat", "Neutral", "Furniture", 450},
        {"Diaper Bag", "Neutral", "Essential", 200},
        {"Feeding Bottle Set", "Neutral", "Essential", 90},
        {"Pacifier Set", "Neutral", "Essential", 40},
        {"Diaper Pack (100pcs)", "Neutral", "Essential", 150},
        {"Baby Shampoo & Soap Set", "Neutral", "Essential", 70},
        {"Baby Blanket (Yellow)", "Neutral", "Clothes", 100},
        {"Play Mat", "Neutral", "Toy", 120},
        {"Baby Carrier", "Neutral", "Furniture", 220},

        {"Pink Dress", "Girl", "Clothes", 150},
        {"Baby Shoes (Pink)", "Girl", "Clothes", 90},
        {"Princess Onesie", "Girl", "Clothes", 110},
        {"Hairband Set", "Girl", "Clothes", 60},
        {"Teddy Bear", "Girl", "Toy", 80},
        {"Doll with Cradle", "Girl", "Toy", 140},
        {"Pink Baby Blanket", "Girl", "Clothes", 120},
        {"Unicorn Plush Toy", "Girl", "Toy", 130},

        {"Blue Romper", "Boy", "Clothes", 100},
        {"Baby Shoes (Blue)", "Boy", "Clothes", 85},
        {"Dinosaur Onesie", "Boy", "Clothes", 115},
        {"Sports-Themed Blanket", "Boy", "Clothes", 130},
        {"Toy Car", "Boy", "Toy", 120},
        {"Football Plush", "Boy", "Toy", 90},
        {"Robot Toy", "Boy", "Toy", 150},
        {"Train Set", "Boy", "Toy", 160}
    };
    return gifts;
}
vector<EventGift> loadEventGifts(string eventID, const vector<Gift>& giftCatalog) {
    vector<EventGift> eventGifts;
    for (const Gift& g : giftCatalog) {
        EventGift eg;
        eg.eventID = eventID;
        eg.gift = g;
        eg.taken = false;
        eventGifts.push_back(eg);
    }
    return eventGifts;
}

// ------------------- READ load FILE --------------------------------------------------------------
vector<EventGift> loadEventGiftsFile(string eventID) {
    vector<EventGift> eventGifts;
    ifstream in("event" + eventID + "_gifts.txt");
    string line;
    if (!in) { return eventGifts; }

    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        EventGift eg;
        string priceStr, takenStr;

        getline(ss, eg.eventID, '|');
        getline(ss, eg.gift.name, '|');
        getline(ss, eg.gift.gender, '|');
        getline(ss, eg.gift.type, '|');
        getline(ss, priceStr, '|');
        getline(ss, takenStr);

        eg.gift.price = stod(priceStr);
        eg.taken = (takenStr == "1" ? true : false);

        eventGifts.push_back(eg);
    }
    in.close();
    return eventGifts;
}
vector<RegisteredGift> loadRegisteredGifts(string eventID) {
    vector<RegisteredGift> regGifts;
    ifstream in("event" + eventID + "_registered.txt");
    string line;
    if (!in) return regGifts;

    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        RegisteredGift rg;
        string priceStr;

        getline(ss, rg.eventID, '|');
        getline(ss, rg.participantName, '|');
        getline(ss, rg.gift.name, '|');
        getline(ss, rg.gift.gender, '|');
        getline(ss, rg.gift.type, '|');
        getline(ss, priceStr, '|');
        getline(ss, rg.source);

        rg.gift.price = stod(priceStr);
        regGifts.push_back(rg);
    }
    in.close();
    return regGifts;
}


// ------------------- SAVE FILE -------------------------------------------------------------------
void saveEventGiftsFile(string eventID, const vector<EventGift>& eventGifts) {
    ofstream out("event" + eventID + "_gifts.txt");
    if (!out) { cout << "Error opening file for writing !" << endl; return; }

    for (const auto& eg : eventGifts) {
        out << eg.eventID << "|"
            << eg.gift.name << "|"
            << eg.gift.gender << "|"
            << eg.gift.type << "|"
            << eg.gift.price << "|"
            << eg.taken << "\n";
    }
    out.close();
}
void saveRegisteredGifts(string eventID, const vector<RegisteredGift>& regGifts) {
    ofstream out("event" + eventID + "_registered.txt");
    if (!out) { cout << "Error opening registered gift file!\n"; return; }

    for (const auto& rg : regGifts) {
        out << rg.eventID << "|"
            << rg.participantName << "|"
            << rg.gift.name << "|"
            << rg.gift.gender << "|"
            << rg.gift.type << "|"
            << rg.gift.price << "|"
            << rg.source << "\n";
    }
    out.close();
}

// ------------------- CHECKING --------------------------------------------------------------
// Return registered?
bool hasRegisteredGift(const string& participantName, const vector<RegisteredGift>& regGifts) {
    for (const auto& rg : regGifts) {
        if (rg.participantName == participantName) return true;
    }
    return false;
}

// --------------------- FUNCTIONS --------------------------------------------------------------------------
// [ADD]
// Filtered
void applyFilters(string eventID, string participantName, vector<EventGift>& eventGiftsCatalog, vector<RegisteredGift>& regGifts, double& sessionTotal) {
    int genderOption;
    string genderFilter = "Any";

    //Gender filter
    while (true) {
        cout << "Choose baby's gender: \n1. Girl\n2. Boy\n3. Neutral\n0. Any\n";
        cout << "Select (0-3): ";
        if (!(cin >> genderOption)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number only.\n";
            continue;
        }
        cin.ignore(10000, '\n');
        cout << "---------------------------------------------------------------------------------" << endl;
        if (genderOption == 1) {
            genderFilter = "Girl";
            break;
        }
        else if (genderOption == 2) {
            genderFilter = "Boy";
            break;
        }
        else if (genderOption == 3) {
            genderFilter = "Neutral";
            break;
        }
        else if (genderOption == 0) {
            break;
        }
        else {
            cout << "ERROR: Only accept numbers 0-3.\n";
        }
    }

    // Price filter
    double maxPrice;
    cout << "Enter maximum price (99999 for no limit): ";
    while (!(cin >> maxPrice)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter a number: ";
    }
    cin.ignore(10000, '\n');
    if (maxPrice == 99999) maxPrice = -1;
    cout << "---------------------------------------------------------------------------------" << endl;

    // Type filter
    vector<string> typeFilter;
    string inputLine;
    cout << "Choose gift type(s) \n1.Clothes \n2.Furniture \n3.Toy \n4.Essential \n\n0.Done\n\n(eg. 1 3 4 0): ";

    getline(cin, inputLine);
    stringstream ssType(inputLine);
    int typeOption;

    while (ssType >> typeOption) {
        if (typeOption == 0) break;
        else if (typeOption == 1) typeFilter.push_back("Clothes");
        else if (typeOption == 2) typeFilter.push_back("Furniture");
        else if (typeOption == 3) typeFilter.push_back("Toy");
        else if (typeOption == 4) typeFilter.push_back("Essential");
        else cout << "Invalid choice: " << typeOption << "\n";
    }
    cout << "---------------------------------------------------------------------------------" << endl;

    //Availability filter
    char availOption;
    bool onlyAvailable = false;
    cout << "Show available only? (y/n): ";
    cin >> availOption;
    cin.ignore(10000, '\n');
    if (availOption == 'y' || availOption == 'Y') onlyAvailable = true;
    cout << "---------------------------------------------------------------------------------" << endl;
    vector<int> indexMap;
    int displayIndex = 1;
    clearScreen();
    cout << "------------------------------------\nFiltered Gifts\n------------------------------------\n";
    cout << left << setw(5) << "No." << setw(25) << "Gift Name" << setw(10) << "Gender" << setw(12) << "Type" << setw(10) << "Price" << setw(10) << "Status" << "\n";
    cout << string(72, '-') << "\n";

    for (int i = 0; i < eventGiftsCatalog.size(); i++) {
        const auto& eg = eventGiftsCatalog[i];
        // see if gifts will be skip
        if (genderFilter != "Any" && eg.gift.gender != genderFilter) continue;
        if (maxPrice != -1 && eg.gift.price > maxPrice) continue;
        if (!typeFilter.empty() && find(typeFilter.begin(), typeFilter.end(), eg.gift.type) == typeFilter.end()) continue;
        if (onlyAvailable && eg.taken) continue;

        cout << left << setw(5) << displayIndex
            << setw(25) << eg.gift.name
            << setw(10) << eg.gift.gender
            << setw(12) << eg.gift.type
            << "RM" << setw(8) << fixed << setprecision(2) << eg.gift.price
            << setw(10) << (eg.taken ? "Taken" : "Available") << "\n";

        indexMap.push_back(i);
        displayIndex++;
    }

    if (indexMap.empty()) {
        cout << "No gifts match filters.\n";
        return;
    }

    cout << "\nEnter gift numbers to buy (0 to finish): ";
    vector<int> chosen;
    string line;
    getline(cin, line);  // read the full line

    stringstream ssChoice(line);
    int choice;
    while (ssChoice >> choice) {
        if (choice == 0) break;
        if (choice > 0 && choice <= indexMap.size()) {
            int index = indexMap[choice - 1];
            if (eventGiftsCatalog[index].taken) {
                char confirm;
                cout << "Warning! " << eventGiftsCatalog[index].gift.name << " is taken. Buy anyway? (y/n): ";
                cin >> confirm;
                cin.ignore(10000, '\n');
                if (confirm != 'y' && confirm != 'Y') {
                    cout << "Skipped." << endl;
                    continue;
                }
            }
            chosen.push_back(index);
        }
        else {
            cout << "Invalid choice: " << choice << ". Try again." << endl;
        }
    }


    // Mark gift as chosen & save
    for (int index : chosen) {
        eventGiftsCatalog[index].taken = true;
        RegisteredGift rg;
        rg.eventID = eventID;
        rg.participantName = participantName;
        rg.gift = eventGiftsCatalog[index].gift;
        rg.source = "Collab";
        regGifts.push_back(rg);
        cout << "You bought: " << eventGiftsCatalog[index].gift.name << "\n";
        sessionTotal += eventGiftsCatalog[index].gift.price;

    }


    saveEventGiftsFile(eventID, eventGiftsCatalog);
    saveRegisteredGifts(eventID, regGifts);
}
// Non-Filtered 
void showAllGifts(string eventID, string participantName, vector<EventGift>& eventGiftsCatalog, vector<RegisteredGift>& regGifts, double& sessionTotal) {
    vector<int> indexMap;
    int displayIndex = 1;

    cout << "------------------------------------\nAll Gifts\n------------------------------------\n";
    cout << left << setw(5) << "No." << setw(25) << "Gift Name" << setw(10) << "Gender" << setw(12) << "Type" << setw(10) << "Price" << setw(10) << "Status" << "\n";
    cout << string(72, '-') << "\n";

    for (int i = 0; i < eventGiftsCatalog.size(); i++) {
        const auto& eg = eventGiftsCatalog[i];
        cout << left << setw(5) << displayIndex
            << setw(25) << eg.gift.name
            << setw(10) << eg.gift.gender
            << setw(12) << eg.gift.type
            << "RM" << setw(8) << fixed << setprecision(2) << eg.gift.price
            << setw(10) << (eg.taken ? "Taken" : "Available") << "\n";
        indexMap.push_back(i);
        displayIndex++;
    }

    cout << "\nEnter gift numbers to buy (0 to finish): ";
    vector<int> chosen;
    int choice;
    while (cin >> choice && choice != 0) {
        if (choice > 0 && choice <= indexMap.size()) {
            int index = indexMap[choice - 1];
            if (eventGiftsCatalog[index].taken) {
                char confirm;
                cout << "Warning! " << eventGiftsCatalog[index].gift.name << " is taken. Buy anyway? (y/n): ";
                cin >> confirm;
                if (confirm != 'y' && confirm != 'Y') { cout << "Skipped.\n"; continue; }
            }
            chosen.push_back(index);
        }
        else { cout << "Invalid choice. Try again.\n"; }
    }

    for (int index : chosen) {
        eventGiftsCatalog[index].taken = true;
        RegisteredGift rg;
        rg.eventID = eventID;
        rg.participantName = participantName;
        rg.gift = eventGiftsCatalog[index].gift;
        rg.source = "Collab";
        regGifts.push_back(rg);
        cout << "You bought: " << eventGiftsCatalog[index].gift.name << "\n";
        sessionTotal += eventGiftsCatalog[index].gift.price;
    }

    saveEventGiftsFile(eventID, eventGiftsCatalog);
    saveRegisteredGifts(eventID, regGifts);
}

// [DELETE]
void deleteRegisteredGift(const string& eventID, const string& participantName, vector<RegisteredGift>& regGifts) {
    bool found = false;
    vector<int> tempIdx;

    cout << "------------------------------------" << endl;
    cout << "       Delete Registered Gift       " << endl;
    cout << "------------------------------------" << endl;
    cout << "Note: Purchased gifts are non-refundable and cannot be deleted.\n";

    // Collect only self-prepared gifts from this participant
    for (size_t i = 0; i < regGifts.size(); i++) {
        if (regGifts[i].participantName == participantName && regGifts[i].source == "SelfPrepared") {
            cout << tempIdx.size() + 1 << ". " << regGifts[i].gift.name << endl;
            tempIdx.push_back(i);
        }
    }

    if (tempIdx.empty()) {
        cout << "You can only delete self-prepared gifts, none found.\n";
        cout << "Press Enter to continue...";
        cin.ignore(10000, '\n');
        cin.get();
        return;
    }

    int choice;
    cout << "Enter the number of the gift to delete (0 to cancel): ";
    cin >> choice;

    if (choice <= 0 || choice > static_cast<int>(tempIdx.size())) return;

    int deleteIndex = tempIdx[choice - 1];
    string giftName = regGifts[deleteIndex].gift.name;

    // Erase from vector
    regGifts.erase(regGifts.begin() + deleteIndex);

    // Save updated list
    saveRegisteredGifts(eventID, regGifts);

    cout << "Gift \"" << giftName << "\" deleted successfully!\n";
    pause();
}


// [VIEW]
void viewRegisteredGifts(const string& eventID, const string& participantName, vector<RegisteredGift>& regGifts) {
    regGifts = loadRegisteredGifts(eventID);
    bool found = false;
    int counter = 1;

    cout << "------------------------------------" << endl;
    cout << "       View Gift Registration       " << endl;
    cout << "------------------------------------" << endl;

    for (size_t i = 0; i < regGifts.size(); i++) {
        if (regGifts[i].participantName == participantName) {
            found = true;
            cout << "#" << counter++ << " " << regGifts[i].gift.name << endl;
            cout << "- Source: " << regGifts[i].source << endl;
            cout << "- Price: RM" << regGifts[i].gift.price << endl;
            cout << endl;

        }
    }

    if (!found) {
        cout << "No registered gifts found.\n";
    }

    pause();
}

// [EDIT] only self prepared gift
void editRegisteredGifts(const string& eventID, const string& participantName, vector<RegisteredGift>& regGifts) {
    cout << "------------------------------------\n";
    cout << "        Edit Registered Gift        \n";
    cout << "------------------------------------\n";
    cout << "Note: Purchased gift is non-refundable, can't be edit.\n";
    vector<int> tempIdx;

    for (size_t i = 0; i < regGifts.size(); i++) {
        if (regGifts[i].participantName == participantName && regGifts[i].source == "SelfPrepared") {
            cout << tempIdx.size() + 1 << ". " << regGifts[i].gift.name << endl;
            tempIdx.push_back(i);
        }
    }

    if (tempIdx.empty()) {
        cout << "You can only edit self-prepared gifts, none found.\n";
        cout << "Press Enter to continue...";
        cin.ignore(10000, '\n');
        cin.get();
        return;
    }

    int choice;
    cout << "Enter the number of the gift to edit (0 to cancel): ";
    cin >> choice;
    if (choice <= 0 || choice > tempIdx.size()) return;

    int editIndex = tempIdx[choice - 1];
    string newName;
    cout << "Enter new gift name: ";
    cin.ignore();
    getline(cin, newName);

    regGifts[editIndex].gift.name = newName;
    saveRegisteredGifts(eventID, regGifts);

    cout << "Gift updated successfully!\n";
    pause();
}
// -------------------------------------------------------------------------------------------------------


// ------------------- DISPLAY MENU ----------------------------------------------------------------
void CollabStoresMenu(string eventID, string participantName, vector<RegisteredGift>& regGifts) {
    double sessionTotal = 0.0;

    char FilterOption;
    vector<Gift> giftCatalog = loadGifts();
    vector<EventGift> eventGiftsCatalog = loadEventGiftsFile(eventID);
    if (eventGiftsCatalog.empty()) eventGiftsCatalog = loadEventGifts(eventID, giftCatalog);

    regGifts = loadRegisteredGifts(eventID);

    clearScreen();

    cout << "Welcome " << participantName << " to Collab Gift Stores!" << endl;
    cout << "------------------------------------\n";
    cout << "          Collab Gift Stores        \n";
    cout << "------------------------------------\n";
    cout << "Would you like to use filter system? (y/n): ";
    cin >> FilterOption;

    clearScreen();
    if (FilterOption == 'y' || FilterOption == 'Y') {
        applyFilters(eventID, participantName, eventGiftsCatalog, regGifts, sessionTotal);
    }
    else {
        showAllGifts(eventID, participantName, eventGiftsCatalog, regGifts, sessionTotal);
    }
    payment(sessionTotal);
    return;
}

void OwnGiftsMenu(string eventID, string participantName, vector<RegisteredGift>& regGifts) {
    string giftName;
    clearScreen();

    cin.ignore();
    cout << "Welcome " << participantName << " to Self-Prepared Gift Registration!" << endl;
    cout << "------------------------------------" << endl;
    cout << "         Self-Prepared Gift         " << endl;
    cout << "------------------------------------" << endl;
    cout << "Enter your gift name: ";
    getline(cin, giftName);

    //create gift struct
    Gift g;
    g.name = giftName;
    g.gender = "-";
    g.type = "-";
    g.price = 0.0;

    // create RegisteredGift struct
    RegisteredGift rg;
    rg.eventID = eventID;
    rg.participantName = participantName;
    rg.gift = g;
    rg.source = "SelfPrepared";

    // Add to list & save
    regGifts.push_back(rg);
    saveRegisteredGifts(eventID, regGifts);

    cout << "Your self-prepared gift has been registered!\n";
}

void GiftMenu(string eventID, string participantName) {
    int option;

    // Load event data at start
    vector<Gift> giftCatalog = loadGifts();
    vector<EventGift> eventGiftsCatalog = loadEventGiftsFile(eventID);
    if (eventGiftsCatalog.empty()) {
        eventGiftsCatalog = loadEventGifts(eventID, giftCatalog);
    }
    vector<RegisteredGift> regGifts = loadRegisteredGifts(eventID);

    while (true) {
        clearScreen();
        int selectionOption;
        cout << "------------------------------------" << endl;
        cout << "          Gift Registration         " << endl;
        cout << "------------------------------------" << endl;
        cout << "1. Add Gifts\n2. Delete Gifts\n3. Edit Gifts\n4. View Gifts" << endl;
        cout << "\nSELECT YOUR OPTION (0 to exit): ";
        if (!(cin >> selectionOption)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (selectionOption) {
        case 0:
            cout << "Exiting..." << endl;
            return;

        case 1:
            clearScreen();
            cout << "------------------------------------" << endl;
            cout << "        Add Gift Registration       " << endl;
            cout << "------------------------------------" << endl;
            cout << "1. Select Gift from collab stores" << endl;
            cout << "2. Register your prepared gift" << endl;
            cout << endl;
            cout << "SELECT YOUR OPTION (0 to exit): ";
            if (!(cin >> option)) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            switch (option) {
            case 0:
                cout << "Exiting..." << endl;
                return;
            case 1:
                clearScreen();
                CollabStoresMenu(eventID, participantName, regGifts);
                break;
            case 2:
                clearScreen();
                OwnGiftsMenu(eventID, participantName, regGifts);
                break;
            default:
                cout << "ERROR: Enter number between 0 - 2 only!" << endl;
                break;
            }
            break;

        case 2:
            clearScreen();
            deleteRegisteredGift(eventID, participantName, regGifts);
            break;

        case 3:
            clearScreen();
            editRegisteredGifts(eventID, participantName, regGifts);
            break;

        case 4:
            clearScreen();
            viewRegisteredGifts(eventID, participantName, regGifts);
            break;

        default:
            cout << "ERROR: Enter number between 0 - 4 only!" << endl;
            pause();
            break;
        }



    }
}
// ------------------- PAYMENT ------------------
void payment(const double& sessionTotal) {
    int option;
    int width = 50;

    if (sessionTotal == 0.0) {
        cout << "No payment needed. Thank you!" << endl;
        pause();
        return;
    }

    cout << endl;
    cout << "[ Payment ]" << endl;
    cout << "Total to pay: RM" << fixed << setprecision(2) << sessionTotal << "\n";
    cout << "1. Bank Account Transfer\n2. E-Wallet" << endl;

    while (true) {
        cout << "\nSelect your payment method (1-2): ";
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Numbers only." << endl;
            continue;
        }

        if (option < 1 || option > 2) {
            cout << "Invalid choice. Please enter 1 or 2." << endl;
            continue;
        }

        cout << string(53, '=') << endl;
        switch (option) {
        case 1:
            cout << "| " << left << setw(width) << "Bank Account Transfer" << " |" << endl;
            cout << "| " << left << setw(width) << "Bank Account Number: 123-456-789" << " |" << endl;
            cout << "| " << left << setw(width) << "Account Name: Baby Shower Co." << " |" << endl;
            cout << "| " << left << setw(width) << "Please send payment proof to:" << " |" << endl;
            cout << "| " << left << setw(width) << "payment@babyshower.com" << " |" << endl;
            break;

        case 2:
            cout << "| " << left << setw(width) << "E-Wallet Payment" << " |" << endl;
            cout << "| " << left << setw(width) << "E-Wallet ID: 011-123456789" << " |" << endl;
            cout << "| " << left << setw(width) << "Please send screenshot of payment to:" << " |" << endl;
            cout << "| " << left << setw(width) << "WhatsApp: 011-123456789" << " |" << endl;
            break;

        default:
            cout << "| " << left << setw(width) << "Invalid option. Please try again." << " |" << endl;
            continue; // go back to ask again
        }

        cout << string(53, '=') << endl;
        pause();   // wait for user before returning
        break;     // exit the while loop after valid choice
    }
}