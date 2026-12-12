#include "PrinterList.h"
#include <iostream>
#include <string>
using namespace std;
PrinterList::PrinterList() :head(nullptr), count(0) {}
PrinterList::~PrinterList() {
	while (head != nullptr) {
		PrinterNode* temp = head;
		head = head->next;
		delete temp;
	}
}
void PrinterList::insertPrinter(const Printer& p) {
	if (p.printerID < 1) {
		cout << "\nInvalid Printer ID! ID must be greater than 0" << endl;
		cout << "\n--------------------------------" << endl << endl;
		return;
	}
	if (p.status != "Available") {
		cout << "\nNew printer must be available! " << endl;
		cout << "\n--------------------------------" << endl << endl;
		return;
	}
	PrinterNode* temp = head;
	while (temp != nullptr) {
		if (temp->data.printerID == p.printerID) {
			cout << "\nThis printer ID already exists! " << endl;
			cout << "\n--------------------------------" << endl << endl;
			return;
		}
		temp = temp->next;
	}
	PrinterNode* newNode = new PrinterNode;
	newNode->data = p;
	newNode->next = nullptr;
	if (head == nullptr) {
		head = newNode;
	}
	else {
		temp = head;
		while (temp->next != nullptr) {
			temp = temp->next;
		}
		temp->next = newNode;
	}
	count++;
	cout << "\nPrinter added successfully!" << endl;
	cout << "\n--------------------------------" << endl << endl;
}
void PrinterList::deletePrinter(int printerID) {
	if (head == nullptr) {
		cout << "\nNo printers!!" << endl;
		cout << "\n--------------------------------" << endl << endl;
		return;
	}
	PrinterNode* temp = head;
	PrinterNode* prev = nullptr;
	while (temp != nullptr && temp->data.printerID != printerID) {
		prev = temp;
		temp = temp->next;
	}
	if (temp == nullptr) {
		cout << "\nPrinter not found!!" << endl;
		cout << "\n--------------------------------" << endl << endl;
		return;
	}
	if (prev == nullptr) {
		head = temp->next;
	}
	else {
		prev->next = temp->next;
	}
	delete temp;
	count--;
	cout << "\nPrinter deleted successfully!" << endl;
	cout << "\n--------------------------------" << endl << endl;
}
Printer* PrinterList::searchPrinter(int printerID) {
	PrinterNode* temp = head;
	while (temp != nullptr) {
		if (temp->data.printerID == printerID) {
			return&temp->data;
		}
		temp = temp->next;
	}
	return nullptr;
}
Printer* PrinterList::getFirstAvailable() {
	PrinterNode* temp = head;
	while (temp != nullptr) {
		if (temp->data.status == "Available") {
			return &temp->data;
		}
		temp = temp->next;
	}
	return nullptr;
}
void PrinterList::displayPrinters() const {
	if (head == nullptr) {
		cout << "\n No printers!! " << endl;
		cout << "\n--------------------------------" << endl << endl;
		return;
	}
	PrinterNode* temp = head;
	cout << "========== All printers ==========" << endl;
	while (temp != nullptr) {
		cout << "Printer ID: " << temp->data.printerID << endl;
		cout << "Printer Name: " << temp->data.printerName << endl;
		cout << "Printer Status: " << temp->data.status << endl;
		cout << "Current Job ID: " << temp->data.currentJobID << endl;
		cout << "\n--------------------------------" << endl << endl;
		temp = temp->next;
	}
	cout << "\nTotal Printers: " << size() << endl;
	cout << "\n--------------------------------" << endl << endl;
}
int PrinterList::size()const { return count; }
int PrinterList::isEmpty()const {
	if (head == nullptr) {
		return 1;
	}
	return 0;
}