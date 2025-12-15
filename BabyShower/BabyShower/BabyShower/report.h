// report.h
#ifndef REPORT_H
#define REPORT_H


#include "GiftRegistration.h"
#include <vector>
using namespace std;

void displayReportMenu(vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedback, UserRole role, const string& userID, const vector<Venue>& venueList);
void individualReport(const vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedback, const vector<Venue>& venueList);

void monitoringReport(const EventSchedule* foundEvent, vector<Issue>& issues, vector<Feedback>& feedback);
void bookingReport(const EventSchedule* foundEvent, const vector<Venue>& venueList);
void logisticReport(const EventSchedule* foundEvent);
void GiftRegistrationReport(const string& eventId, const vector<RegisteredGift>& regGifts);
void overviewReport(vector<EventSchedule>& events, vector<Issue>& issues, vector<Feedback>& feedbacks, UserRole role, const string& userID);
void logisticsReport(const string& eventId);
void logisticsSummaryReport();
void displayEventIdsForLogisticsReporting();

#endif