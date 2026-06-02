#pragma once
#include "Exhibit.h"
#include <vector>
#include <string>
#include <map>
#include <set>

using namespace std;

class MuseumManager {
private:
    vector<Exhibit> exhibits;
    int nextId;
    const string dataFile = "museum_data.txt";

    void SaveToFile();
    void LoadData();
    bool IsDuplicateName(const string& name) const;
    string GetCategoryFromExhibit(const Exhibit& ex);

public:
    MuseumManager();
    ~MuseumManager();

    void AddExhibit();
    void ShowAllExhibits();
    void SearchExhibit();
    void EditExhibit();
    void DeleteExhibit();
    void ShowStatistics();
    void ExportToTXT();
};