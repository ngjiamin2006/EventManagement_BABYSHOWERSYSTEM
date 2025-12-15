#include "EventMonitoring.h"
#include "Utils.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <fstream>
#include "DataStructure.h"


using namespace std;

//Otherwise of event location, event time, event date, event details, included the vendors those are under mine 

// ---------- Helper Functions ----------
string getRegisteredPaxStr(const vector<Registration>& regs, const string& eventID);

string getMealStr(int n);

vector<EventSchedule> getFilterEvent(const vector<EventSchedule>& events, const string& loggedInUserID);

void inputMealAndAllergy(Participant& p);

// ---------- Read file ----------
void readRegistrationFile(const string& filename,  vector<Registration>& regs);
// ---------- Write file ----------
void writeRegistrationFile(const string& filename, const vector<Registration>& regs);

// ---------- Participants Manage ----------
void deleteParticipant(vector<Registration>& regs, const vector<EventSchedule>& events, const string& loggedInuserID);

void editParticipant(vector<Registration>& regs, const vector<EventSchedule>& events, const string& loggedInuserID);

void showParticipants(const vector<Registration>& regs, const vector<EventSchedule>& events, const string& loggedInuserID, const string& msg);

string trimQuotes(const string& str);


void addRegistration(vector<Registration>& regs, const vector<EventSchedule>& events, const vector<Issue>& issues, vector<Venue>& venues, const vector<Feedback>& feedbacks, const string& loggedInuserID);

// ---------- Menus ---------- 

void mainRegistrationMenu(vector<Registration>& regs, vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedbacks, vector<Venue>& venues, const string& loggedInuserID, UserRole role);
