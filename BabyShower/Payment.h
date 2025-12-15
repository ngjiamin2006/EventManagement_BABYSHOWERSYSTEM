#pragma once
#include <string>
#include "DataStructure.h"

using namespace std;

// Print receipt to console
void printReceipt(const EventSchedule& event);

// Process checkout; returns true if paid successfully
bool checkout(EventSchedule& event);


