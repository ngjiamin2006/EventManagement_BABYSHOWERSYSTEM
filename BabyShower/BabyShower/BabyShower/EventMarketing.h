#ifndef EVENTMARKETING_H
#define EVENTMARKETING_H

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

struct MarketingInfo {
    string upcomingEvent;
    string date;
    string venue;
    string promotion;
    string featuredGuest;
    int daysLeft;
    vector<string> testimonials;
    vector<string> sponsors;
    vector<string> activities;
};

MarketingInfo marketingData = {
    "Baby Shower Celebration",
    "25 Sept 2025",
    "Sunshine Hall",
    "First 50 guests receive a free baby gift bag!",
    "Dr. Lee (Baby Care Specialist)",
    10,
    {"'Best baby shower ever!' – Sarah",
     "'Great food and activities!' – John",
     "'So memorable!' – Emily"},
    {"BabyWorld™", "Sunshine Foods", "HappyToys"},
    {"Baby Quiz", "Lucky Draw (Prizes worth RM500)", "Baby Photo Contest"}
};

// Show marketing
void showEventMarketing(const string& pageName) {
    cout << "\n=== Event Marketing (" << pageName << ") ===\n";
    cout << " Next Event: " << marketingData.upcomingEvent << endl;
    cout << " Date: " << marketingData.date << endl;
    cout << " Venue: " << marketingData.venue << endl;
    cout << "\n Promotion: " << marketingData.promotion << endl;
    cout << "\n Featured Guest: " << marketingData.featuredGuest << endl;
    cout << "\n Only " << marketingData.daysLeft << " days left!" << endl;

    // Random testimonial
    if (!marketingData.testimonials.empty()) {
        srand(time(0));
        cout << "\n" << marketingData.testimonials[rand() % marketingData.testimonials.size()] << endl;
    }

    cout << "\n Sponsors:" << endl;
    for (auto& s : marketingData.sponsors) cout << "- " << s << endl;

    cout << "\n Activities:" << endl;
    for (auto& a : marketingData.activities) cout << "- " << a << endl;

    cout << "\n Save the date: " << marketingData.date << " – Don’t miss it!" << endl;
    cout << "================================\n";
}

#endif

