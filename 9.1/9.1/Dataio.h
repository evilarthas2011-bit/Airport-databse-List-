#pragma once
#include <string>
#include <iostream>

using namespace std;

struct Time {
    int year, month, day, hour, min;
};

struct Airport {
    int number;
    string type;
    string destination;
    Time timeo, timei;
};


struct Node {
    Airport data;    
    Node* next;     
    Node* prev;      
};

struct List {
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0; 
};

enum Type { Chart, Reg, Priam, Tranz, Styic };

int getSafeInt(string message);
int getMaxDays(int year, int month);
string getSafeString(string message);

void TmO(Airport* temp);
void TmI(Airport* temp);
void Enter(Airport* temp);

void addToList(List& list);
void clearList(List& list);
void removeNode(List& list, Node* target);
void editAirport(List& list);

void printList(List& list);
void printTable(List& list);
void printSingleAirport(Airport& d);


Airport* listToArray(List& list);

void arrayToList(List& list, Airport* arr, int size);


string EnumString(int index);