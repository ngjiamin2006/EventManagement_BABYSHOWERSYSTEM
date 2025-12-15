#pragma once
#include <string>
#include <vector>
#include <fstream>  
#include "Utils.h"
#include "DataStructure.h"
using namespace std;

// --------- Helper Functions ----------
string getEventStatusString(int n);
int getEventIndexByID(const vector<EventSchedule>& events, const string& input);
int findEventByIDWithStatuses(const vector<EventSchedule>& events, string msg, const vector<string>& allowedStatuses);

// --------- ID Generation ----------
string generateNextID(const vector<Issue>& issues, const vector<Feedback>& feedbacks, char type);

// --------- File I/O ----------
void readCreatedEventFile(const string& filename, vector<EventSchedule>& events);
void readIssuesFromFile(const string& filename, vector<Issue>& issues);
void readFeedbacksFromFile(const string& filename, vector<Feedback>& feedbacks);
void readHostFromFile(const string& filename, vector<Host>& hosts);
void readAttendanceFromFile(const string& filename, vector<Registration>& regs);

void writeCreatedEventFile(const string& filename, const vector<EventSchedule> events);
void writeIssuesToFile(const string& filename, const vector<Issue>& issues );
void writeFeedbacksToFile(const string& filename, const vector<Feedback>& feedbacks);
void writeAttendanceToFile(const string& filename, const vector<Registration>& regs);
// --------- Event Monitoring ----------
void displayEventsTable(const vector<EventSchedule>& events, const vector<Registration>& regs);
void displayEventSummaryDetails(const EventSchedule& after, int i, const EventSchedule* before,const vector<Issue>& issues, const vector<Feedback>& feedbacks);
int selectEventStatus();
void showEventDetails(const EventSchedule& e, const vector<Issue>& issues, const vector<Feedback>& feedbacks, const vector<Registration>& regs, bool clear);
void quickUpdateEventStatus(vector<EventSchedule>& events, const vector<Issue>& issues, const vector<Feedback>& feedbacks, const vector<Registration>& regs);

// --------- Issues & Feedback ----------
void editIssue(vector<Issue>& issues, const vector<EventSchedule>& events);
void editFeedback(vector<Feedback>& feedbacks, const vector<EventSchedule>& events);

void addIssue(vector<Issue>& issues, const vector<EventSchedule>& events, UserRole role);
void addFeedback(vector<Feedback>& feedbacks, const vector<EventSchedule>& events, const string& userID, UserRole role);

void showAllIssues(const vector<EventSchedule>& events, const vector<Issue>& issues, UserRole role, const string& userID);
void showAllFeedback(const vector<EventSchedule>& events, const vector<Feedback>& feedbacks, UserRole role, const string& userID);
void showEventIssues(const EventSchedule& event, const vector<Issue>& issues);
void showEventFeedback(const EventSchedule& event, const vector<Feedback>& feedbacks);

void deleteIssue(vector<Issue>& issues, vector<EventSchedule>& events);
void deleteFeedback(vector<Feedback>& feedbacks, vector<EventSchedule> & events);
void showGuestFeedback(const vector<EventSchedule>& events, const vector<Feedback>& feedbacks, const string& guestContact);

// --------- Attendance ----------
void viewAttendance(const vector<Registration>& regs, const vector<EventSchedule>& events, UserRole role, const string& userID);
void markAttendance(const vector<EventSchedule>& events, vector<Registration>& regs, UserRole role, const string& userID);
void manageAttendance(const vector<EventSchedule>& events, vector<Registration>& regs, UserRole role, const string& userID);

// --------- Menu ----------
void showDetails(const vector<EventSchedule>& events, const vector<Issue>& issues, const vector<Feedback>& feedbacks, bool isIssue, UserRole role, const string& userID);
void mainEventMonitoringMenu(vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedbacks, vector<Registration>& regs, UserRole role, const string& userID);