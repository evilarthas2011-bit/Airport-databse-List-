#pragma once
#include "Dataio.h" 
#include <string>

using namespace std;


long long getTimeWeight(Time t);
int calculateFlightTime(Airport data);
string toLowerManual(string s);






void linearSearchAndEdit(List& list);

void sortShell(Airport* arr, int n, int criterion, bool ascending);

void searchAndSortShell(List& mainList, string*& history, int& hCount, bool binary);