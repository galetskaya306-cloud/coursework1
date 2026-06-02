#include "Exhibit.h"

Exhibit::Exhibit() : id(0), SortYear(0) {}

Exhibit::Exhibit(int i, string n, string a, string d, string m, string desc, string loc, string date)
    : id(i), Name(n), Author(a), Dating(d), Material(m), Description(desc), Location(loc), ReceiptDate(date) {
    ParseSortYear();
}

void Exhibit::ParseSortYear() {
    SortYear = 0;
    for (char c : Dating) {
        if (isdigit(c)) {
            SortYear = SortYear * 10 + (c - '0');
        }
    }
}

string Exhibit::ToFileString() const {
    stringstream ss;
    ss << "ID: " << id << "\n";
    ss << "Name: " << Name << "\n";
    ss << "Author: " << Author << "\n";
    ss << "Dating: " << Dating << "\n";
    ss << "Material: " << Material << "\n";
    ss << "Description: " << Description << "\n";
    ss << "Location: " << Location << "\n";
    ss << "Date: " << ReceiptDate << "\n";
    ss << "---\n";
    return ss.str();
}

Exhibit Exhibit::FromFileString(const string& data) {
    Exhibit ex;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) {
        if (line.find("ID: ") == 0)
            ex.id = stoi(line.substr(4));
        else if (line.find("Name: ") == 0)
            ex.Name = line.substr(6);
        else if (line.find("Author: ") == 0)
            ex.Author = line.substr(8);
        else if (line.find("Dating: ") == 0)
            ex.Dating = line.substr(8);
        else if (line.find("Material: ") == 0)
            ex.Material = line.substr(10);
        else if (line.find("Description: ") == 0)
            ex.Description = line.substr(13);
        else if (line.find("Location: ") == 0)
            ex.Location = line.substr(10);
        else if (line.find("Date: ") == 0)
            ex.ReceiptDate = line.substr(6);
    }
    ex.ParseSortYear();
    return ex;
}

void Exhibit::PrintFullInfo() const {
    cout << "============================================================" << endl;
    cout << "ID: " << id << endl;
    cout << "Name: " << Name << endl;
    cout << "Author: " << Author << endl;
    cout << "Dating: " << Dating << endl;
    cout << "Material: " << Material << endl;
    cout << "Description: " << Description << endl;
    cout << "Location: " << Location << endl;
    cout << "Date: " << ReceiptDate << endl;
    cout << "============================================================" << endl;
}