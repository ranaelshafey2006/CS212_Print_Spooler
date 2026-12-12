#include <iostream>
#include <string>
#include "Queue.h"
using namespace std;

int main() {
    JobQueue q;
    int choice;

    do {
        cout << "\n===== Print Queue Menu =====\n";
        cout << "1. Insert a job\n";
        cout << "2. Delete a job (print next)\n";
        cout << "3. Display the queue\n";
        cout << "4. Show the first job\n";
        cout << "5. Cancel a job by ID\n";
        cout << "6. Check if the queue is empty\n";
        cout << "7. Display the size of the queue\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice) {

        case 1: {
            PrintJob job{};
            cout << "Enter job ID: ";
            cin >> job.jobID;
            cout << "Enter number of pages: ";
            cin >> job.numberOfPages;
            cout << "Enter file name: ";
            cin >> job.fileName;
            job.userName = "User";
            job.status = "Waiting";
            job.printerID = 0;

            if (q.enqueue(job))
                cout << "Job inserted successfully.\n";
            else
                cout << "Invalid job (ID and pages must be 1 or more).\n";
            break;
        }

        case 2: {
            PrintJob job{};
            if (q.dequeue(job))
                cout << "Deleted job: ID " << job.jobID << ", file " << job.fileName << endl;
            else
                cout << "Queue is Empty (Underflow)\n";
            break;
        }

        case 3:
            q.displayQueue();
            break;

        case 4: {
            PrintJob job{};
            if (q.front(job))
                cout << "First job: ID " << job.jobID << ", file " << job.fileName << endl;
            else
                cout << "Queue is Empty\n";
            break;
        }

        case 5: {
            int id;
            cout << "Enter job ID to cancel: ";
            cin >> id;
            if (q.removeByID(id))
                cout << "Job cancelled.\n";
            else
                cout << "Job not found.\n";
            break;
        }

        case 6:
            if (q.isEmpty())
                cout << "Queue is Empty\n";
            else
                cout << "Queue is NOT Empty\n";
            break;

        case 7:
            cout << "Queue Size: " << q.size() << endl;
            break;

        case 8:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid Choice\n";
        }

    } while (choice != 8);

    return 0;
}