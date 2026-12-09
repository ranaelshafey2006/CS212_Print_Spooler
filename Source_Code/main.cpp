#include<iostream>
#include<string>


#include"PrintJob.h"
#include"Queue.h"
#include"Stack.h"
#include"JobBST.h"
#include"PrinterList.h"

using namespace std;

int main() {

    JobQueue waitingJobs;
    JobStack printedJobs;
    JobBST jobTree;
    PrinterList printers;

    PrintJob currentJob{};
    bool isPrinting = false;

    int choice;
    do
    {
        cout << "\n========== PRINT SPOOLER SYSTEM ==========" << endl;
        cout << "1. Add New Print Job" << endl;
        cout << "2. Process Next Print Job"<<endl;
        cout << "3. Finish Current Print Job" << endl;
        cout << "4. Cancel Print Job" << endl;
        cout << "5. Search for a Print Job" << endl;
        cout << "6. Display Waiting Print Jobs"<<endl;
        cout << "7. Display Printed Jobs"<<endl;
        cout << "8. Manage Printers"<<endl;
        cout << "9. Display All Print Jobs" << endl;
        cout << "10. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;


        switch (choice)
        {
        case 1:
        {
            // Add New Print Job

            PrintJob job{};

            cout << "\n Enter Job ID: ";
            cin >> job.jobID;

            cout << "\nEnter File Name: ";
            cin >> job.fileName;

            cout << "\nEnter Number of pages: ";
            cin >> job.numberOfPages;

            cout << "\nEnter User name: ";
            cin >> job.userName;


            // validation
            if (job.jobID < 1) 
            {
                cout << "Invalid Job ID! ID must be greater than 0." << endl;
                break;
            }
            if (job.numberOfPages < 1) 
            {
                cout << "Invalid number of pages!" << endl;
                break;
            }
            // Duplicate ID
            if (jobTree.searchJob(job.jobID) != nullptr) 
            {
                cout << "This Job ID already exists!" << endl;
                break;
            }


            job.status = "Waiting";
            job.printerID = 0;

            // Add job to queue and BST
            if (waitingJobs.enqueue(job))
            {
                if (jobTree.insertJob(job))
                {
                    cout << "Print Job added successfully!" << endl;
                }
                else
                {
                    waitingJobs.removeByID(job.jobID);
                    cout << "Failed to add Job to BST." << endl;
                }
            }
            else
            {
                cout << "Failed to add Print Job to Queue." << endl;
            }
           
            break;
        }
        case 2:
        {

            // Process Next Print Job

            // 1. Check if another job is printing
            if (isPrinting)
            {
                cout << "Another job is already printing!" << endl;
                break;
            }

            // 2. Check if the queue is empty
            if (waitingJobs.isEmpty()) 
            {
                cout << "No waiting jobs to process!" << endl;
                break;
            }

            // 3. Check if a printer is available
           
            // We used Printer* because the function returns a pointer to the printer itself.
            Printer* availablePrinter = printers.getFirstAvailable();

            if (availablePrinter == nullptr)
            {
                cout << "No available printers at the moment!" << endl;
                break;
            }

           
            // Pull the first job from the queue

            PrintJob job{};

            if (!waitingJobs.dequeue(job))
            {
                cout << "Failed to retrieve the next print job!" << endl;
                break;
            }

            // Assigning the printer and updating the job status

            currentJob = job;
            currentJob.status = "Printing";
            currentJob.printerID = availablePrinter->printerID;


            availablePrinter->status = "Busy";

            isPrinting = true;

            // looking for the version stored in the BST in order to update its data.
            PrintJob* storedJob = jobTree.searchJob(currentJob.jobID);

            if (storedJob != nullptr)
            {
                storedJob->status = currentJob.status;
                storedJob->printerID = currentJob.printerID;
            }


            cout << "Job is now printing!" << endl;
            cout << "Job ID: " << currentJob.jobID << endl;
            cout << "Printer ID: " << currentJob.printerID << endl;
 

            break;
        }
        case 3:
            cout << "Finish Current Print Job" << endl;

        case 4:
            cout << "Cancel Print Job" << endl;
            break;

        case 5:
            cout << "Search for a Print Job" << endl;
            break;

        case 6:
            cout << "Display waiting Print Jobs" << endl;
            break;

        case 7:
            cout << "Display Printed Jobs" << endl;
            break;

        case 8:
            cout << "Manage Printers" << endl;
            break;

        case 9:
            cout << "Display All Print Jobs" << endl;
            break;

        case 10:
            cout << "Exiting Program..." << endl;
            break;

        default:
            cout << "Invalid choice! Please try again." << endl;
        }


    } while (choice!=10);
    return 0;
}