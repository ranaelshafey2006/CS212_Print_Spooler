#include <iostream>
#include <string>
#include "PrinterList.h"
#include "PrintJob.h"
using namespace std;
int main() {
    PrinterList printers;
    int choice;

    do {
        cout << "===== CHOOSE SERVICE =====" << endl;
        cout << "1. Add a printer" << endl;
        cout << "2. Delete a printer" << endl;
        cout << "3. Search for a printer" << endl;
        cout << "4. Display all printers" << endl;
        cout << "5. Find first available printer" << endl;
        cout << "6. Exit" << endl;
        cout << "Choose a service: ";
        cin >> choice;
        switch (choice) {

        case 1: {
            Printer p;

            cout << "Enter printer ID: ";
            cin >> p.printerID;
            cout << "............" << endl;
            cin.ignore();

            cout << "Enter printer name: ";
            getline(cin, p.printerName);
            cout << "............" << endl;
            cout << "Enter status: ";
            cin >> p.status;
            cout << "............" << endl;
            printers.insertPrinter(p);
            break;
        }

        case 2: {
            int id;

            cout << "Enter printer ID to delete: ";
            cin >> id;
            cout << "............" << endl;

            printers.deletePrinter(id);
            break;
        }

        case 3: {
            int id;

            cout << "Enter printer ID to search: ";
            cin >> id;
            cout << "............" << endl;
            Printer* found = printers.searchPrinter(id);

            if (found != nullptr) {
                cout << "Printer found!" << endl;
                cout << "--------"<<endl;
                cout << "ID: " << found->printerID << endl;
                cout << "Name: " << found->printerName << endl;
                cout << "Status: " << found->status << endl;
            }
            else {
                cout << "\nPrinter not found!" << endl;
                cout << "\n--------------------------------" << endl << endl;
            }

            break;
        }

        case 4:
            printers.displayPrinters();
            break;

        case 5: {
            Printer* available = printers.getFirstAvailable();

            if (available != nullptr) {
                cout << "First available printer:" << endl;
                cout << "ID: " << available->printerID << endl;
                cout << "Name: " << available->printerName << endl;
                cout << "Status: " << available->status << endl;
            }
            else {
                cout << "\nNo available printers!" << endl;
                cout << "\n--------------------------------" << endl << endl;
            }

            break;
        }

        case 6:
            cout << "\nExiting program..." << endl;
            cout << "\n--------------------------------" << endl << endl;
            break;

        default:
            cout << "\nInvalid choice! Try again." << endl;
            cout << "\n--------------------------------" << endl << endl;
        }
    } while (choice != 6);
    return 0;
}