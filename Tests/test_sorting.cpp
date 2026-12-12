#include <iostream>
#include "Sorting.h"

using namespace std;

int main()
{
    JobQueue waitingJobs;
    int choice;

    do
    {
        cout << "===== Print Spooler Sorting =====" << endl;
        cout << "1. Add a Waiting Job" << endl;
        cout << "2. Display Waiting Jobs" << endl;
        cout << "3. Sort Jobs by Number of Pages" << endl;
        cout << "4. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            PrintJob job{};

            cout << "\nEnter Job ID: ";
            cin >> job.jobID;

            cout << "Enter Number of Pages: ";
            cin >> job.numberOfPages;

            cin.ignore();

            cout << "Enter File Name: ";
            getline(cin, job.fileName);

            cout << "Enter User Name: ";
            getline(cin, job.userName);

            job.status = "Waiting";
            job.printerID = 0;

            if (waitingJobs.enqueue(job))
                cout << "\nJob added successfully!\n\n";
            else
                cout << "\nInvalid Job ID or Number of Pages!\n\n";

            break;
        }

        case 2:
        {
            waitingJobs.displayQueue();
            break;
        }

        case 3:
        {
            PrintJob sortedJobs[MAX_JOBS];

            int n = sortWaitingJobs(waitingJobs, sortedJobs);

            if (n > 0)
            {
                cout << "\n===== Sorted Waiting Jobs =====\n\n";

                for (int i = 0; i < n; i++)
                {
                    cout << "Job ID: " << sortedJobs[i].jobID << endl;
                    cout << "File Name: " << sortedJobs[i].fileName << endl;
                    cout << "Number of Pages: " << sortedJobs[i].numberOfPages << endl;
                    cout << "User Name: " << sortedJobs[i].userName << endl;
                    cout << "Status: " << sortedJobs[i].status << endl;

                    cout << "----------------------------------\n";
                }

                cout << endl;
            }

            break;
        }

        case 4:
        {
            cout << "\nExiting Sorting Menu...\n";
            break;
        }

        default:
        {
            cout << "\nInvalid choice! Please try again.\n\n";
        }

        }

    } while (choice != 4);

    return 0;
}
