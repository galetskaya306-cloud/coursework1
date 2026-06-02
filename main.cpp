#include "MuseumManager.h"
#include <windows.h>
#include <conio.h>   

void SetRussianLocale() {
}

void ShowMainMenu() {
    system("cls");
    cout << "\n===========================================" << endl;
    cout << "       MUSEUM EXHIBITS MANAGEMENT" << endl;
    cout << "===========================================" << endl;
    cout << endl;
    cout << "  1. Add Exhibit" << endl;
    cout << "  2. View All Exhibits" << endl;
    cout << "  3. Search Exhibit" << endl;
    cout << "  4. Edit Exhibit" << endl;
    cout << "  5. Delete Exhibit" << endl;
    cout << "  6. Statistics" << endl;
    cout << "  7. Export Data" << endl;
    cout << endl;
    cout << "  0. Exit" << endl;
    cout << "===========================================" << endl;
    cout << " Your choice: ";
}

int main() {
    SetRussianLocale();
    MuseumManager museum;

    string choice;
    while (true) {
        ShowMainMenu();
        getline(cin, choice);

        if (choice == "1") {
            museum.AddExhibit();
        }
        else if (choice == "2") {
            museum.ShowAllExhibits();
        }
        else if (choice == "3") {
            museum.SearchExhibit();
        }
        else if (choice == "4") {
            museum.EditExhibit();
        }
        else if (choice == "5") {
            museum.DeleteExhibit();
        }
        else if (choice == "6") {
            museum.ShowStatistics();
        }
        else if (choice == "7") {
            museum.ExportToTXT();
        }
        else if (choice == "0") {
            cout << "\nGoodbye! Data saved.\n" << endl;
            break;
        }
        else {
            cout << "\nERROR: Invalid menu choice.\n";
            cout << "Press any key...";
            (void)_getch();
        }
    }
    return 0;
}