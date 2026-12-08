#include "PrinterList.h"
#include <iostream>
#include <string>
using namespace std;
PrinterList::PrinterList():head(nullptr),count(0){}
PrinterList::~PrinterList() {
	while (head != nullptr) {
		PrinterNode* temp = head;
		head = head->next;
		delete temp;
	}
}
void PrinterList::insertPrinter(const Printer& p) {
	if (p.printerID < 1) {
		cout << "Printer ID must be greater than 0 " << endl;
		return;
	}
	if (p.status != "Available" && p.status != "Busy" && p.status != "Offline") {
		cout << "Status must be Available ,Busy,or Offline" << endl;
		return;
	}
	PrinterNode* temp = head;
	while (temp != nullptr) {
		if (temp->data.printerID == p.printerID) {
			cout << "This printer already exists " << endl;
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
	cout << "Printer added successfully" << endl;
}
void PrinterList::deletePrinter(int printerID) {
	if (head == nullptr) {
		cout << "No printers" << endl;
		return;
	}
	PrinterNode* temp = head;
	PrinterNode* prev = nullptr;
	while (temp != nullptr && temp->data.printerID != printerID) {
		prev = temp;
		temp = temp->next;
	}
	if (temp == nullptr) {
		cout << "Printer not found" << endl;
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
	cout << "Printer deleted successfully" << endl;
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
		cout << "No printers " << endl;
		return;
	}
	PrinterNode* temp = head;
	cout << "===== All printers =====" << endl;
	while (temp != nullptr) {
		cout << "Printer ID: " << temp->data.printerID << endl;
		cout << "Printer name: " << temp->data.printerName << endl;
		cout << "Printer status: " << temp->data.status << endl;
		temp = temp->next;
	}
}
int PrinterList::size()const { return count; }
int PrinterList::isEmpty()const {
	if (head == nullptr) {
		return 1;
	}
	return 0;
}