#pragma once
#include "DataStructure.h"
#include <iostream>
#include <vector>
#include <string>
#include <regex>
#include <algorithm>
#include <cctype> 
using namespace std;

void clearScreen();
void pause();
vector<string> split(const string& str, char delimiter);
bool hostOwnsEvent(const EventSchedule& e, const string& hostID);
// === Validation Messagesn ===
void errorMessageNumber();
void validFormat();
string getMealStr(int n);

// === Validation Functions ===
bool checkPhone(const string& str);
bool checkDigit(const string& str);
int findCreatedEventByID(const vector<EventSchedule> & events, string msg);
int chooseOneToFive(const string& msg);
string trim(const string& text);
string toLower(const string& text);

int getValidIntegerInput(const string& prompt, int minValue = INT_MIN, int maxValue = INT_MAX);
double getValidDoubleInput(const string& prompt, double minValue = 0.0);
char getValidYesNoInput(const string& prompt);
string getValidDateInput(const string& prompt);
void clearInputBuffer();
bool isValidVenueID(int venueId, vector<Venue> venueList);
bool isVenueBooked(const string& date, int venueId);