#include<iostream>
#include"Stack.h"

using namespace std;

int main() {


	JobStack printedJobs;

	int choice;

	do {

		cout << "\n===== Stack Menu =====\n";
		cout << "1. Push an element\n";
		cout << "2. Pop an element\n";
		cout << "3. Display the stack\n";
		cout << "4. Peek (View the top element)\n";
		cout << "5. Check if stack is empty\n";
		cout << "6. Check if stack is full\n";
		cout << "7. Size of the stack\n";
		cout << "8. Exit\n";
		cout << "Enter Your Choice: ";
		cin >> choice;

		switch (choice) {

		case 1: {

			PrintJob job{};

			cout << "Enter Job ID: ";
			cin >> job.jobID;

			cout << "Enter Number of Pages: ";
			cin >> job.numberOfPages;

			cin.ignore();

			cout << "Enter File Name: ";
			getline(cin, job.fileName);

			cout << "Enter User Name: ";
			getline(cin, job.userName);

			job.status = "Printed";

			printedJobs.push(job);

			cout << "Job Added Successfully!" << endl;

			break;
		}

		case 2: {

			PrintJob removedJob;

			if (!printedJobs.isEmpty()) {

				printedJobs.pop(removedJob);

				cout << "Job Removed Successfully!" << endl;
				cout << "Job ID: " << removedJob.jobID << endl;
			}
			else {
				cout << "Stack is Empty!" << endl;
			}

			break;
		}

		case 3: 

			printedJobs.display();

			break;


		case 4: {

			PrintJob job{};

			if (printedJobs.peek(job)) {

				cout << "Top Element" << endl;
				cout << "Job ID: " << job.jobID << endl;
				cout << "File Name: " << job.fileName << endl;
				cout << "User Name: " << job.userName << endl;
				cout << "Number Of Pages: " << job.numberOfPages << endl;
				cout << "Status: " << job.status << endl;
			}
			else {
				cout << "Stack is Empty!" << endl;
			}

			break;
		}

		case 5:

			if (printedJobs.isEmpty()) {
				cout << "Stack is Empty!" << endl;
			}
			else {
				cout << "Stack is Not Empty!" << endl;
			}

			break;


		case 6:

			cout << "Stack is not Full (Linked List has no fixed size)." << endl;

			break;


		case 7:

			cout << "Number of Elements: " << printedJobs.size() << endl;

			break;


		case 8:

			cout << "Exiting Program..." << endl;

			break;


		default:

			cout << "Invalid Choice! Try Again." << endl;
		}
	} while (choice != 8);


	return 0;
}