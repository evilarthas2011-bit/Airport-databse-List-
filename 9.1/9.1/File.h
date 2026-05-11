#pragma once
#include "Dataio.h" 
#include <string>
#include <fstream>
#include <locale>

using namespace std;


string postfix(string filename, bool binary);
ofstream new_DB(string& filename, bool binary);
bool remove_DB(string filename, bool binary);



void save_DB_List(string filename, List& list, bool binary, bool append);
void pushBack(List& list, Airport& data);
void load_DB_List(string filename, List& list, bool binary);
void save_DB_Array(string filename, Airport* data, int count, bool binary, bool append);

void add_to_history(string*& history, int& count, string filename);
void remove_from_history(string*& history, int& count, string filename);
void print_history(string* history, int count);
void save_history_to_disk(string* history, int count);
void load_history_from_disk(string*& history, int& count);
