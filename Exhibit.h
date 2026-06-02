#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <ctime>

using namespace std;

class Exhibit {
public:
    int id;
    string Name;
    string Author;
    string Dating;
    string Material;
    string Description;
    string Location;
    string ReceiptDate;
    int SortYear;

    Exhibit();
    Exhibit(int i, string n, string a, string d, string m, string desc, string loc, string date);

    void ParseSortYear();
    string ToFileString() const;
    static Exhibit FromFileString(const string& data);
    void PrintFullInfo() const;
};