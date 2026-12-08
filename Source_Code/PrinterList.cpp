 #include"PrinterList.h"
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
bool PrinterList::insertPrinter(const Printer& p) {
	if (p.printerID < 1)return false;
	if (p.status != "Available" && p.status != "Busy" && p.status != "Offline") {
		return false;
	}
	PrinterNode* newNode = new PrinterNode;
			delete newNode;
			return;
		}
		temp = temp->next;
	}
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
}
bool PrinterList::deletePrinter(int printerID) {
	if (head == nullptr) {
		cout << "NO PRINTERS!" << endl;
		return;
	}
	int id;
	PrinterNode* temp = head;
	PrinterNode* prev = nullptr;
	while (temp != nullptr && temp->printerID != id) {
		prev = temp;
		temp = temp->next;
	}
	if (temp == nullptr) {
		cout << "printer not found!!" << endl;
	}
	else {
		if (prev == nullptr) {
			head = temp->next;
		}
		else {
			prev->next = temp->next;
		}
		delete temp;
	}
}
Printer* PrinterList::searchPrinter(int printerID) {
	int id;
	PrinterNode* temp = head;
	while (temp != nullptr) {
		if (temp->printerID == id) {
			return;
		}
		temp = temp->next;
	}
}
void displayPrinter() {
	if (head == nullptr) {
		cout << "NO PRINTERS!" << endl;
		return;
	}
	PrinterNode* temp = head;
	while (temp != nullptr) {
		temp = temp->next;
	}
}