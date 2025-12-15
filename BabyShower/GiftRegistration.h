#ifndef GIFTREGISTRATION_H
#define GIFTREGISTRATION_H

#include <string>
#include <vector>
using namespace std;

// ------------------- STRUCTS -------------------
struct Gift {
    string name;
    string gender;
    string type;
    double price;
};

struct EventGift {
    string eventID;
    Gift gift;
    bool taken;
};

struct RegisteredGift {
    string eventID;
    string participantName;
    Gift gift;
    string source; // "Collab" or "SelfPrepared"
};

// ------------------- LOAD -------------------
vector<Gift> loadGifts();
vector<EventGift> loadEventGifts(string eventID, const vector<Gift>& giftCatalog);
vector<EventGift> loadEventGiftsFile(string eventID);
vector<RegisteredGift> loadRegisteredGifts(string eventID);

// ------------------- SAVE -------------------
void saveEventGiftsFile(string eventID, const vector<EventGift>& eventGifts);
void saveRegisteredGifts(string eventID, const vector<RegisteredGift>& regGifts);

// ------------------- CHECK -------------------
bool hasRegisteredGift(const string& participantName, const vector<RegisteredGift>& regGifts);

// ------------------- CORE FUNCTIONS -------------------
// Add gifts
void applyFilters(string eventID, string participantName, vector<EventGift>& eventGiftsCatalog, vector<RegisteredGift>& regGifts, double& sessionTotal);
void showAllGifts(string eventID, string participantName, vector<EventGift>& eventGiftsCatalog, vector<RegisteredGift>& regGifts, double& sessionTotal);

// Delete gifts
void deleteRegisteredGift(const string& eventID, const string& participantName, vector<RegisteredGift>& regGifts);

// View gifts
void viewRegisteredGifts(const string& eventID, const string& participantName, vector<RegisteredGift>& regGifts);

// Edit gifts
void editRegisteredGifts(const string& eventID, const string& participantName, vector<RegisteredGift>& regGifts);

// ------------------- MENUS -------------------
void CollabStoresMenu(string eventID, string participantName, vector<RegisteredGift>& regGifts);
void OwnGiftsMenu(string eventID, string participantName, vector<RegisteredGift>& regGifts);
void GiftMenu(string eventID, string participantName);

// ------------------- PAYMENT -------------------
void payment(const double& sessionTotal);

#endif // GIFTREGISTRATION_H
