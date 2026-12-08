#include"Stack.h"
#include <iostream>
using namespace std;



	//constructor
	JobStack::JobStack() {
		top = nullptr;
		count = 0;
	}


	//Destructor
	JobStack::~JobStack() {

		while (top != nullptr) {

			Node* temp = top;
			top = top->next;

			delete temp;
		}
	}


	//isEmpty
	bool JobStack::isEmpty() const {
		return top == nullptr;
	}


	//push
	void JobStack::push(const PrintJob& job) {

		Node* newNode = new Node;

		newNode->data = job;
		newNode->next = top;

		top = newNode;
		count++;
	}


	//pop
	void JobStack::pop(PrintJob& removedJob) {

		if (isEmpty()) {

			return;
		}

		Node* temp = top;

		removedJob = top->data;

		top = top->next;

		delete temp;
		count--;
	}


	//peek
	void JobStack::peek(PrintJob& job) const {


		job = top->data;
	}


	//size
	int JobStack::size() {
		return count;
	}


	//Display
	void JobStack::display() const {

		if (isEmpty()) {
			cout << "No Printed jobs yet!" << endl;
			return;
		}

		Node* current = top;

		cout << "Recently Printed Jobs: " << endl;

		while (current != nullptr) {

			cout << "Job ID: " << current->data.jobID << endl;
			cout << "File Name: " << current->data.fileName << endl;
			cout << "User Name: " << current->data.userName << endl;
			cout << "Number of pages: " << current->data.numberOfPages << endl;
			cout << "Status: " << current->data.status << endl;

			cout << "--------------------" << endl;

			current = current->next;
		}
	}
