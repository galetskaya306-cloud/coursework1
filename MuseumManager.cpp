#define _CRT_SECURE_NO_WARNINGS
#include "MuseumManager.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cctype>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <map>
#include <set>

using namespace std;

// ==========  ŒÕ—“–” “Œ– » ƒ≈—“–” “Œ– ==========
MuseumManager::MuseumManager() : nextId(1) {
    LoadData();
}

MuseumManager::~MuseumManager() {
    SaveToFile();
}

// ========== –¿¡Œ“¿ — ‘¿…À¿Ã» ==========
void MuseumManager::SaveToFile() {
    ofstream file(dataFile);
    if (file.is_open()) {
        for (const auto& ex : exhibits) {
            file << ex.ToFileString();
        }
        file.close();
    }
}

void MuseumManager::LoadData() {
    ifstream file(dataFile);
    if (!file.is_open()) {
        return;
    }

    exhibits.clear();
    stringstream block;
    string line;
    bool hasData = false;

    while (getline(file, line)) {
        if (line == "---") {
            if (hasData) {
                Exhibit ex = Exhibit::FromFileString(block.str());
                exhibits.push_back(ex);
                block.str("");
                block.clear();
                hasData = false;
            }
        }
        else {
            block << line << "\n";
            hasData = true;
        }
    }

    nextId = 1;
    for (const auto& ex : exhibits) {
        if (ex.id >= nextId) {
            nextId = ex.id + 1;
        }
    }
}

// ========== œ–Œ¬≈– ¿ ƒ”¡À» ¿“Œ¬ ==========
bool MuseumManager::IsDuplicateName(const string& name) const {
    for (const auto& ex : exhibits) {
        if (ex.Name == name) {
            return true;
        }
    }
    return false;
}

// ========== Œœ–≈ƒ≈À≈Õ»≈  ¿“≈√Œ–»» (¿Õ√À»…— »… ¬¬Œƒ) ==========
string MuseumManager::GetCategoryFromExhibit(const Exhibit& ex) {
    string name = ex.Name;
    string material = ex.Material;
    string description = ex.Description;

    transform(name.begin(), name.end(), name.begin(), ::tolower);
    transform(material.begin(), material.end(), material.begin(), ::tolower);
    transform(description.begin(), description.end(), description.begin(), ::tolower);

    if (name.find("painting") != string::npos ||
        name.find("landscape") != string::npos ||
        name.find("portrait") != string::npos ||
        material.find("canvas") != string::npos ||
        material.find("oil") != string::npos) {
        return "Painting";
    }
    if (name.find("amphora") != string::npos ||
        name.find("vase") != string::npos ||
        name.find("pottery") != string::npos ||
        description.find("excavation") != string::npos ||
        description.find("archaeolog") != string::npos) {
        return "Archaeology";
    }
    if (name.find("sword") != string::npos ||
        name.find("saber") != string::npos ||
        name.find("blade") != string::npos ||
        name.find("weapon") != string::npos) {
        return "Weapon";
    }
    if (name.find("coin") != string::npos ||
        name.find("ruble") != string::npos ||
        name.find("numismatic") != string::npos) {
        return "Numismatics";
    }
    return "Other";
}

// ========== ƒŒ¡¿¬À≈Õ»≈ › —œŒÕ¿“¿ ==========
void MuseumManager::AddExhibit() {
    system("cls");
    cout << "\n===========================================" << endl;
    cout << " ADD NEW EXHIBIT" << endl;
    cout << "===========================================\n" << endl;

    string name, author, dating, material, description, location, receiptDate;

    cout << "Name: ";
    getline(cin, name);

    if (IsDuplicateName(name)) {
        cout << "\nERROR: Exhibit with name \"" << name << "\" already exists!" << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    cout << "Author (Enter - Unknown): ";
    getline(cin, author);
    if (author.empty()) author = "Unknown";

    cout << "Dating: ";
    getline(cin, dating);

    cout << "Material: ";
    getline(cin, material);

    cout << "Description: ";
    getline(cin, description);

    cout << "Location: ";
    getline(cin, location);

    cout << "Date (DD.MM.YYYY, Enter - today): ";
    getline(cin, receiptDate);
    if (receiptDate.empty()) {
        time_t now = time(0);
        tm ltm;
        localtime_s(&ltm, &now);
        receiptDate = (ltm.tm_mday < 10 ? "0" + to_string(ltm.tm_mday) : to_string(ltm.tm_mday)) + "." +
            (ltm.tm_mon + 1 < 10 ? "0" + to_string(ltm.tm_mon + 1) : to_string(ltm.tm_mon + 1)) + "." +
            to_string(ltm.tm_year + 1900);
    }

    Exhibit newEx(nextId++, name, author, dating, material, description, location, receiptDate);
    exhibits.push_back(newEx);
    SaveToFile();

    cout << "\nExhibit successfully added! ID: " << newEx.id << endl;
    cout << "\nPress any key...";
    (void)_getch();
}

// ========== œ–Œ—ÃŒ“– ¬—≈’ › —œŒÕ¿“Œ¬ ==========
void MuseumManager::ShowAllExhibits() {
    system("cls");
    cout << "============================================================" << endl;
    cout << " ALL MUSEUM EXHIBITS" << endl;
    cout << "============================================================\n" << endl;

    if (exhibits.empty()) {
        cout << " No exhibits in the museum. Add the first one!" << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    cout << " How to sort exhibits?\n" << endl;
    cout << " 1. By ID (order of addition)" << endl;
    cout << " 2. By name (A-Z)" << endl;
    cout << " 3. By author (A-Z)" << endl;
    cout << " 4. By dating (old to new)" << endl;
    cout << "\n 0. No sorting" << endl;
    cout << "\n Your choice: ";

    string sortChoice;
    getline(cin, sortChoice);

    vector<Exhibit> sortedList = exhibits;

    if (sortChoice == "1") {
        sort(sortedList.begin(), sortedList.end(), [](const Exhibit& a, const Exhibit& b) { return a.id < b.id; });
        cout << "\n Sorting by ID\n" << endl;
    }
    else if (sortChoice == "2") {
        sort(sortedList.begin(), sortedList.end(), [](const Exhibit& a, const Exhibit& b) { return a.Name < b.Name; });
        cout << "\n Sorting by name\n" << endl;
    }
    else if (sortChoice == "3") {
        sort(sortedList.begin(), sortedList.end(), [](const Exhibit& a, const Exhibit& b) { return a.Author < b.Author; });
        cout << "\n Sorting by author\n" << endl;
    }
    else if (sortChoice == "4") {
        sort(sortedList.begin(), sortedList.end(), [](const Exhibit& a, const Exhibit& b) { return a.SortYear < b.SortYear; });
        cout << "\n Sorting by dating (old to new)\n" << endl;
    }
    else {
        cout << "\n No sorting\n" << endl;
    }

    cout << " Total exhibits: " << sortedList.size() << "\n" << endl;

    int counter = 1;
    for (const auto& ex : sortedList) {
        cout << "============================================================" << endl;
        cout << "Exhibit #" << counter++ << endl;
        cout << "============================================================" << endl;
        cout << "ID: " << ex.id << endl;
        cout << "Name: " << ex.Name << endl;
        cout << "Author: " << ex.Author << endl;
        cout << "Dating: " << ex.Dating << endl;
        cout << "Material: " << ex.Material << endl;
        cout << "Description: " << ex.Description << endl;
        cout << "Location: " << ex.Location << endl;
        cout << "Date: " << ex.ReceiptDate << endl;
        cout << endl;
    }

    cout << "============================================================" << endl;
    cout << "\nPress any key...";
    (void)_getch();
}

// ========== œŒ»—  › —œŒÕ¿“¿ ==========
void MuseumManager::SearchExhibit() {
    system("cls");
    cout << "\n===========================================" << endl;
    cout << " SEARCH EXHIBIT" << endl;
    cout << "===========================================\n" << endl;

    if (exhibits.empty()) {
        cout << " No exhibits in the museum." << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    cout << "Enter keyword to search (name, author, description): ";
    string keyword;
    getline(cin, keyword);

    transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);

    vector<Exhibit> results;
    for (const auto& ex : exhibits) {
        string name = ex.Name, author = ex.Author, desc = ex.Description;
        transform(name.begin(), name.end(), name.begin(), ::tolower);
        transform(author.begin(), author.end(), author.begin(), ::tolower);
        transform(desc.begin(), desc.end(), desc.begin(), ::tolower);

        if (name.find(keyword) != string::npos ||
            author.find(keyword) != string::npos ||
            desc.find(keyword) != string::npos) {
            results.push_back(ex);
        }
    }

    if (results.empty()) {
        cout << "\nNo exhibits found." << endl;
    }
    else {
        cout << "\nFound exhibits: " << results.size() << "\n" << endl;
        for (const auto& ex : results) {
            ex.PrintFullInfo();
        }
    }

    cout << "\nPress any key...";
    (void)_getch();
}

// ========== –≈ƒ¿ “»–Œ¬¿Õ»≈ › —œŒÕ¿“¿ ==========
void MuseumManager::EditExhibit() {
    system("cls");
    cout << "\n===========================================" << endl;
    cout << " EDIT EXHIBIT" << endl;
    cout << "===========================================\n" << endl;

    if (exhibits.empty()) {
        cout << " No exhibits in the museum." << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    cout << "Enter exhibit ID: ";
    string input;
    getline(cin, input);

    int id;
    try {
        id = stoi(input);
    }
    catch (...) {
        cout << "\nERROR: ID must be a number!" << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    auto it = find_if(exhibits.begin(), exhibits.end(), [id](const Exhibit& e) { return e.id == id; });
    if (it == exhibits.end()) {
        cout << "\nExhibit with ID " << id << " not found!" << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    Exhibit& ex = *it;
    cout << "\nEditing exhibit:" << endl;
    ex.PrintFullInfo();

    cout << "\nLeave field empty to keep current value.\n" << endl;

    string newName;
    cout << "New name (" << ex.Name << "): ";
    getline(cin, newName);
    if (!newName.empty()) {
        if (newName != ex.Name && IsDuplicateName(newName)) {
            cout << "\nERROR: Exhibit with name \"" << newName << "\" already exists!" << endl;
            cout << "\nPress any key...";
            (void)_getch();
            return;
        }
        ex.Name = newName;
    }

    string newAuthor;
    cout << "New author (" << ex.Author << "): ";
    getline(cin, newAuthor);
    if (!newAuthor.empty()) ex.Author = newAuthor;

    string newDating;
    cout << "New dating (" << ex.Dating << "): ";
    getline(cin, newDating);
    if (!newDating.empty()) {
        ex.Dating = newDating;
        ex.ParseSortYear();
    }

    string newMaterial;
    cout << "New material (" << ex.Material << "): ";
    getline(cin, newMaterial);
    if (!newMaterial.empty()) ex.Material = newMaterial;

    string newDesc;
    cout << "New description (" << ex.Description << "): ";
    getline(cin, newDesc);
    if (!newDesc.empty()) ex.Description = newDesc;

    string newLoc;
    cout << "New location (" << ex.Location << "): ";
    getline(cin, newLoc);
    if (!newLoc.empty()) ex.Location = newLoc;

    string newDate;
    cout << "New date (" << ex.ReceiptDate << "): ";
    getline(cin, newDate);
    if (!newDate.empty()) ex.ReceiptDate = newDate;

    SaveToFile();
    cout << "\nData successfully updated!" << endl;
    cout << "\nPress any key...";
    (void)_getch();
}

// ========== ”ƒ¿À≈Õ»≈ › —œŒÕ¿“¿ ==========
void MuseumManager::DeleteExhibit() {
    system("cls");
    cout << "\n===========================================" << endl;
    cout << " DELETE EXHIBIT" << endl;
    cout << "===========================================\n" << endl;

    if (exhibits.empty()) {
        cout << " No exhibits in the museum." << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    cout << "Enter exhibit ID: ";
    string input;
    getline(cin, input);

    int id;
    try {
        id = stoi(input);
    }
    catch (...) {
        cout << "\nERROR: ID must be a number!" << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    auto it = find_if(exhibits.begin(), exhibits.end(), [id](const Exhibit& e) { return e.id == id; });
    if (it == exhibits.end()) {
        cout << "\nExhibit with ID " << id << " not found!" << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    Exhibit exhibit = *it;
    cout << "\nExhibit to delete:" << endl;
    cout << "============================================================" << endl;
    cout << "Name: " << exhibit.Name << endl;
    cout << "Author: " << exhibit.Author << endl;
    cout << "Dating: " << exhibit.Dating << endl;
    cout << "Material: " << exhibit.Material << endl;
    cout << "Description: " << exhibit.Description << endl;
    cout << "Location: " << exhibit.Location << endl;
    cout << "============================================================\n" << endl;

    cout << "Are you sure? (yes/no): ";
    string confirmation;
    getline(cin, confirmation);

    transform(confirmation.begin(), confirmation.end(), confirmation.begin(), ::tolower);
    if (confirmation == "yes" || confirmation == "y") {
        exhibits.erase(it);
        SaveToFile();
        cout << "\nExhibit ID " << id << " deleted!" << endl;
    }
    else {
        cout << "\nDeletion cancelled." << endl;
    }

    cout << "\nPress any key...";
    (void)_getch();
}

// ========== —“¿“»—“» ¿ ==========
void MuseumManager::ShowStatistics() {
    system("cls");
    cout << "\n===========================================" << endl;
    cout << " COLLECTION STATISTICS" << endl;
    cout << "===========================================\n" << endl;

    if (exhibits.empty()) {
        cout << " No data for statistics." << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    cout << "Total exhibits: " << exhibits.size() << "\n" << endl;

    map<string, int> categoryCount;
    for (const auto& ex : exhibits) {
        categoryCount[GetCategoryFromExhibit(ex)]++;
    }

    cout << "Distribution by category:" << endl;
    int maxCount = 0;
    for (const auto& pair : categoryCount) {
        if (pair.second > maxCount) maxCount = pair.second;
    }

    for (const auto& pair : categoryCount) {
        cout << "  " << pair.first << ": " << pair.second << " (";
        int barLength = (maxCount > 0) ? (pair.second * 30 / maxCount) : 0;
        for (int i = 0; i < barLength; i++) cout << "#";
        cout << ")" << endl;
    }

    map<string, int> locationCount;
    for (const auto& ex : exhibits) {
        locationCount[ex.Location]++;
    }

    cout << "\nExhibits by location:" << endl;
    for (const auto& pair : locationCount) {
        cout << "  " << pair.first << ": " << pair.second << endl;
    }

    if (!exhibits.empty()) {
        const Exhibit* oldest = &exhibits[0];
        const Exhibit* newest = &exhibits[0];

        for (const auto& ex : exhibits) {
            if (ex.SortYear < oldest->SortYear && ex.SortYear != 0) oldest = &ex;
            if (ex.SortYear > newest->SortYear) newest = &ex;
        }

        cout << "\nOldest exhibit: " << oldest->Name << " (" << oldest->Dating << ")" << endl;
        cout << "Newest exhibit: " << newest->Name << " (" << newest->Dating << ")" << endl;
    }

    set<string> authors;
    for (const auto& ex : exhibits) {
        if (ex.Author != "Unknown") authors.insert(ex.Author);
    }

    if (!authors.empty()) {
        cout << "\nAuthors in collection (" << authors.size() << "):" << endl;
        for (const auto& a : authors) {
            cout << "  - " << a << endl;
        }
    }

    cout << "\nPress any key...";
    (void)_getch();
}

// ========== › —œŒ–“ ƒ¿ÕÕ€’ ==========
void MuseumManager::ExportToTXT() {
    system("cls");
    cout << "\n===========================================" << endl;
    cout << " EXPORT DATA" << endl;
    cout << "===========================================\n" << endl;

    if (exhibits.empty()) {
        cout << " No data to export." << endl;
        cout << "\nPress any key...";
        (void)_getch();
        return;
    }

    cout << "Select export format:\n" << endl;
    cout << " 1. To Notepad (export.txt)" << endl;
    cout << " 2. To CSV (export.csv)" << endl;
    cout << "\n 0. Back" << endl;
    cout << "\n Your choice: ";

    string choice;
    getline(cin, choice);

    if (choice == "1") {
        ofstream file("export.txt");
        if (file.is_open()) {
            file << "============================================================\n";
            file << "                MUSEUM EXHIBITS\n";
            file << "============================================================\n\n";

            for (const auto& ex : exhibits) {
                file << "ID: " << ex.id << "\n";
                file << "Name: " << ex.Name << "\n";
                file << "Author: " << ex.Author << "\n";
                file << "Dating: " << ex.Dating << "\n";
                file << "Material: " << ex.Material << "\n";
                file << "Description: " << ex.Description << "\n";
                file << "Location: " << ex.Location << "\n";
                file << "Date: " << ex.ReceiptDate << "\n";
                file << "------------------------------------------------------------\n";
            }
            file.close();
            cout << "\nData exported to export.txt" << endl;
        }
        else {
            cout << "\nError creating file!" << endl;
        }
    }
    else if (choice == "2") {
        ofstream file("export.csv");
        if (file.is_open()) {
            file << "ID;Name;Author;Dating;Material;Description;Location;Date\n";
            for (const auto& ex : exhibits) {
                file << ex.id << ";"
                    << ex.Name << ";"
                    << ex.Author << ";"
                    << ex.Dating << ";"
                    << ex.Material << ";"
                    << ex.Description << ";"
                    << ex.Location << ";"
                    << ex.ReceiptDate << "\n";
            }
            file.close();
            cout << "\nData exported to export.csv" << endl;
        }
        else {
            cout << "\nError creating file!" << endl;
        }
    }
    else {
        cout << "\nExport cancelled." << endl;
    }

    cout << "\nPress any key...";
    (void)_getch();
}