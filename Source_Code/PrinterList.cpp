#include"PrinterList.h"
#include <iostream>
#include <string>
using namespace std;
struct printer {
	int id;
	string name;
	string status;
	printer* next;
};
printer* head = nullptr;
void insertprinter() {
	printer* newNode = new printer;
	cout << "Enter printer ID:" << endl;
	cin >> newNode->id;
	printer* temp = head;
	while (temp != nullptr) {
		if (temp->id == newNode->id) {
			cout << "This printer already exists!!" << endl;
			delete newNode;
			return;
		}
		temp = temp->next;
	}
	cout << "Enter printer name: " << endl;
	cin >> newNode->name;
	cout << "Enter printer status: " << endl;
	cin >> newNode->status;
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
	cout << "Printer added successfully" << endl;
}
void deleteprinter() {
	if (head == nullptr) {
		cout << "NO PRINTERS!" << endl;
		return;
	}
	int id;
	cout << "Enter printer id you want to delete: " << endl;
	cin >> id;
	printer* temp = head;
	printer* prev = nullptr;
	while (temp != nullptr && temp->id != id) {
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
		cout << "Printer deleted successfully " << endl;
	}
}
void searchprinter() {
	int id;
	cout << "Enter printer ID to search: " << endl;
	cin >> id;
	printer* temp = head;
	while (temp != nullptr) {
		if (temp->id == id) {
			cout << "Printer found!" << endl;
			cout << "ID:" << temp->id << endl;
			cout << "Name: " << temp->name << endl;
			cout << "Status: " << temp->status << endl;
			return;
		}
		temp = temp->next;
	}
	cout << "Printer not found;" << endl;
}
void displayprinter() {
	if (head == nullptr) {
		cout << "NO PRINTERS!" << endl;
		return;
	}
	printer* temp = head;
	cout << "=====All printers=====" << endl;
	while (temp != nullptr) {
		cout << "Printer ID: " << temp->id << endl;
		cout << "Printer name: " << temp->name << endl;
		cout << "Printer status: " << temp->status << endl;
		temp = temp->next;
	}
}
