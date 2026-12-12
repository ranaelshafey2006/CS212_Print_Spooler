#include<iostream>
#include<string>
#include<limits>
#include <sstream>


#include"PrintJob.h"
#include"Queue.h"
#include"Stack.h"
#include"JobBST.h"
#include"Sorting.h"
#include"PrinterList.h"

using namespace std;

bool getValidNumber(int& number)
{
    string input;
    char extra;

    while (true)
    {

        if (!(cin >> input))
        {
            return false;
        }


        stringstream ss(input);

        if (ss >> number && !(ss >> extra))
        {
            return true;
        }

        cout << "Invalid input! Please enter a valid integer: ";
    }
}

int main() {

    JobQueue waitingJobs;
    JobStack printedJobs;
    JobBST jobTree;
    PrinterList printers;


    int choice;
    do
    {

        cout << "\n========== SYSTEM STATUS ==========" << endl << endl;
        cout << "Waiting Jobs: " << waitingJobs.size() << endl;
        cout << "Printed Jobs: " << printedJobs.size() << endl;
        cout << "Total Jobs: " << jobTree.size() << endl;
        cout << "Total Printers: " << printers.size() << endl;


        cout << "\n========== PRINT SPOOLER SYSTEM ==========" << endl << endl;
        cout << "1. Add New Print Job" << endl;
        cout << "2. Process Next Print Job"<<endl;
        cout << "3. Finish Current Print Job" << endl;
        cout << "4. Cancel Print Job" << endl;
        cout << "5. Reprint Last Job" << endl;
        cout << "6. Search for a Print Job" << endl;
        cout << "7. Display Waiting Print Jobs"<<endl;
        cout << "8. Display Printed Jobs"<<endl;
        cout << "9. Manage Printers"<<endl;
        cout << "10. Display All Print Jobs" << endl;
        cout << "11. Remove Cancelled Job Record" << endl;
        cout << "12. Sort Waiting Jobs by Number of Pages" << endl;
        cout << "13. Exit" << endl;

        cout << "\nEnter your choice: ";
        if (!getValidNumber(choice))
        {
            cout << "\nInput ended. Exiting Program..." << endl;
            return 0;
        }


        switch (choice)
        {
            // Add New Print Job
        case 1:
        {

            if (jobTree.size() >= MAX_JOBS)
            {
                cout << "Maximum number of Print Jobs reached!" << endl;
                break;
            }
            PrintJob job{};
            // Get job ID
            cout << "\n Enter Job ID: ";
            if (!getValidNumber(job.jobID))
            {
                cout << "\nInput ended. Exiting Program..." << endl;
                return 0;
            }
            // Validate Job ID
            if (job.jobID < 1)
            {
                cout << "Invalid Job ID! ID must be greater than 0." << endl;
                break;
            }

            // Check for Duplicate ID
            if (jobTree.searchJob(job.jobID) != nullptr)
            {
                cout << "This Job ID already exists!" << endl;
                break;
            }


            // Get file name
            cout << "\nEnter File Name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            do
            {
                if (!getline(cin, job.fileName))
                {
                    cout << "\nInput ended. Exiting Program..." << endl;
                    return 0;
                }

                if (job.fileName.empty())
                {
                    cout << "File Name cannot be empty! Please enter again: ";
                }

            } while (job.fileName.empty());

            // Get number of pages
            cout << "\nEnter Number of pages: ";
            if (!getValidNumber(job.numberOfPages))
            {
                cout << "\nInput ended. Exiting Program..." << endl;
                return 0;
            }

            // Get user name
            cout << "Enter User name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            do
            {
                if (!getline(cin, job.userName))
                {
                    cout << "\nInput ended. Exiting Program..." << endl;
                    return 0;
                }

                if (job.userName.empty())
                {
                    cout << "User Name cannot be empty! Please enter again: ";
                }

            } while (job.userName.empty());


            // validation
            if (job.numberOfPages < 1) 
            {
                cout << "Invalid number of pages!" << endl;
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
        // Process Next Print Job
        case 2:
        {

            // 1. Check if the queue is empty
            if (waitingJobs.isEmpty()) 
            {
                cout << "No waiting jobs to process!" << endl;
                break;
            }

            // 2. Check if a printer is available
            Printer* availablePrinter = printers.getFirstAvailable();

            if (availablePrinter == nullptr)
            {
                cout << "No available printers at the moment!" << endl;
                break;
            }

           
            // 3. Get the next job without removing it
            PrintJob job{};


            if (!waitingJobs.front(job))
            {
                cout << "Failed to retrieve the next print job!" << endl;
                break;
            }

            // 4. Find the job in the BST
            PrintJob* storedJob = jobTree.searchJob(job.jobID);


            if (storedJob == nullptr) 
            {
                cout << "Job not found in the BST!" << endl;
                break;
            }

            // 5. Remove the job from the queue
            if (!waitingJobs.dequeue(job))
            {
                cout << "Failed to retrieve the next print job!" << endl;
                break;
            }


            availablePrinter->status = "Busy";
            availablePrinter->currentJobID = job.jobID;


            // 6. Update the job stored in the BST
            storedJob->status = "Printing";
            storedJob->printerID = availablePrinter->printerID;


            cout << "Job is now printing!" << endl;
            cout << "Job ID: " << job.jobID << endl;
            cout << "Printer ID: " << availablePrinter->printerID << endl;


            break;
        }
        // Finish Current Print Job
        case 3: 
        {
             
            int printerID;

            cout << "\n========== Printer Information ==========" << endl;
            printers.displayPrinters();


            // 1. Get the Printer ID from the user
            cout << "\nEnter Printer ID: ";
            if (!getValidNumber(printerID))
            {
                cout << "\nInput ended. Exiting Program..." << endl;
                return 0;
            }

            // 2. Search for the Printer in the Linked List
            Printer* printer = printers.searchPrinter(printerID);

            // Check if the Printer exists
            if (printer == nullptr)
            {
                cout << "Printer not found!" << endl;
                break;
            }

            // 3. Check if the Printer is currently printing a job
            if (printer->status != "Busy" || printer->currentJobID == 0) 
            {
                cout << "No job is currently printing on this printer!" << endl;
                break;
            }


            // 4. Search for the Current Job in the BST

            // We use a pointer to modify the original Job stored in the BST, not just a copy.
            PrintJob* storedJob = jobTree.searchJob(printer->currentJobID);

            // Check if the Job exists
            if (storedJob == nullptr)
            {
                cout << "Job not found in the BST!" << endl;
                break;
            }


            // 5. Update the Job status in BST to Completed
            storedJob->status = "Completed";


            // 6. Push the completed Job into the Stack
            printedJobs.push(*storedJob);


            // 7. Make the Printer available again
            printer->status = "Available";
            printer->currentJobID = 0;


            // 8. Display completion message
            cout << "Print Job completed successfully!" << endl;
            cout << "Job ID: " << storedJob->jobID << endl;
            cout << "Printer ID: " << printer->printerID << endl;


            break;
        }
        // Cancel Print Job
        case 4:
        {

            // 1. Get the Job ID from the user
            int jobID;


            cout << "\nEnter Job ID: ";
            if (!getValidNumber(jobID))
            {
                cout << "\nInput ended. Exiting Program..." << endl;
                return 0;
            }

            // 2. Search for the Job in the BST
            PrintJob* storedJob = jobTree.searchJob(jobID);

            // Check if the Job exists
            if (storedJob == nullptr)
            {
                cout << "Job not found!" << endl;
                break;
            }


            // 4. Remove the waiting job from the Queue
            if (storedJob->status == "Waiting")
            {
                if (waitingJobs.removeByID(jobID))
                {
                    storedJob->status = "Cancelled";

                    cout << "Print Job cancelled successfully!" << endl;
                    cout << "Job ID: " << jobID << endl;
                }
                else 
                {
                    cout << "Failed to remove the Job from the Queue!" << endl;
                }
            }
            // 5. Find the Printer assigned to this Job
            else if (storedJob->status == "Printing")
            {
                Printer* printer = printers.searchPrinter(storedJob->printerID);


                // Check if the Printer exists and is printing this Job
                if (printer == nullptr || printer->currentJobID != jobID) 
                {
                    cout << "Printer information is inconsistent!" << endl;
                    break;
                }

                // 6. Release the Printer
                printer->status = "Available";
                printer->currentJobID = 0;

                // 7. Update the Job status
                storedJob->status = "Cancelled";
                storedJob->printerID = 0;


                cout << "Print Job cancelled successfully!" << endl;
                cout << "Job ID: " << jobID << endl;
                cout << "Printer ID: " << printer->printerID << endl;
            }
            else if (storedJob->status == "Completed")
            {
                cout << "Cannot cancel a completed job!" << endl;
            }
            else if (storedJob->status == "Cancelled") 
            {
                cout << "This job has already been cancelled!" << endl;
            }
            else 
            {
                cout << "Invalid Job status!" << endl;
            }

            break;
        }
        // Reprint Last Job
        case 5:
        {
            // 1. Check if the Stack is empty
            if (printedJobs.isEmpty())
            {
                cout << "No printed jobs available to reprint!" << endl;
                break;
            }

            // 2. Get the last printed Job without removing it
            PrintJob job{};

            if (!printedJobs.peek(job))
            {
                cout << "Failed to retrieve the last printed job!" << endl;
                break;
            }

            // 3. Reset the Job information
            job.status = "Waiting";
            job.printerID = 0;

            // 4. Find the original Job in the BST
            PrintJob* storedJob = jobTree.searchJob(job.jobID);

            // Check if the Job exists
            if (storedJob == nullptr)
            {
                cout << "Job not found in the BST!" << endl;
                break;
            }

            // Check if the Job is Completed
            if (storedJob->status != "Completed")
            {
                cout << "Only Completed jobs can be reprinted!" << endl;
                break;
            }

            // 5. Add the Job back to the Queue
            if (waitingJobs.enqueue(job))
            {
                // 6. Update the Job stored in the BST
                storedJob->status = "Waiting";
                storedJob->printerID = 0;

                // 7. Remove the Job from the Stack
                PrintJob removedJob{};
                printedJobs.pop(removedJob);

                cout << "Job added back to the Waiting Queue successfully!" << endl;
            }
            else
            {
                cout << "Failed to reprint the Job!" << endl;
                break;
            }

          
            break;
        }
        // Search for a Print Job
        case 6: 
        {

            // 1. Get the Job ID from the user
            int jobID;

            cout << "\nEnter Job ID: ";
            if (!getValidNumber(jobID))
            {
                cout << "\nInput ended. Exiting Program..." << endl;
                return 0;
            }

            // 2. Search for the Job in the BST
            PrintJob* storedJob = jobTree.searchJob(jobID);


            // Check if the Job exists
            if (storedJob == nullptr) 
            {
                cout << "Job not found!" << endl;
                break;
            }

            // 3. Display the Job information
            cout << "\nJob ID: " << storedJob->jobID << endl;
            cout << "File Name: " << storedJob->fileName << endl;
            cout << "Number of Pages: " << storedJob->numberOfPages << endl;
            cout << "User Name: " << storedJob->userName << endl;
            cout << "Status: " << storedJob->status << endl;
            cout << "Printer ID: " << storedJob->printerID << endl;

            break;
        }
        // Display Waiting Print Jobs
        case 7:
        {


            // 2. Display the Queue
            waitingJobs.displayQueue();

            break;
        }
            

        case 8:
        {
            // Display Printed Jobs

            printedJobs.display();

            break;
        }
        // Manage Printers
        case 9:
        {
            int printerChoice;

            do 
            {
                cout << "\n========== Manage Printers ==========" << endl;
                cout << "\nTotal Printers: " << printers.size() << endl;


                if (printers.isEmpty()) 
                {
                    cout << "No printers available." << endl;
                
                }

                cout << "\n1. Add Printer" << endl;
                cout << "2. Remove Printer" << endl;
                cout << "3. search for Printers" << endl;
                cout << "4. Display All Printers" << endl;
                cout << "5. Set Printer Offline" << endl;
                cout << "6. Set Printer Online" << endl;
                cout << "7. Back to Main Menu" << endl;

                cout << "\nEnter your choice: ";
                if (!getValidNumber(printerChoice))
                {
                    cout << "\nInput ended. Exiting Program..." << endl;
                    return 0;
                }


                switch (printerChoice) 
                {
                    // Add Printer
                case 1:
                {
                    // 1. Create a new Printer
                    Printer printer{};


                    // 2. Get Printer ID
                    cout << "\nEnter Printer ID: ";
                    if (!getValidNumber(printer.printerID))
                    {
                        cout << "\nInput ended. Exiting Program..." << endl;
                        return 0;
                    }


                    // 3. Get Printer Name
                    cout << "Enter Printer Name: ";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    do
                    {
                        if (!getline(cin, printer.printerName))
                        {
                            cout << "\nInput ended. Exiting Program..." << endl;
                            return 0;
                        }

                        if (printer.printerName.empty())
                        {
                            cout << "Printer Name cannot be empty! Please enter again: ";
                        }

                    } while (printer.printerName.empty());

                 

                    // 4. Set the initial Printer status
                    printer.status = "Available";
                    printer.currentJobID = 0;

                    // 5. Insert the Printer into the Linked List
                    printers.insertPrinter(printer);


                    break;
                }
                // Remove Printer
                case 2:
                {
                    // 1. Get the Printer ID
                    int printerID;

                    cout << "\nEnter Printer ID: ";
                    if (!getValidNumber(printerID))
                    {
                        cout << "\nInput ended. Exiting Program..." << endl;
                        return 0;
                    }

                    // 2. Search for the Printer in the Linked List
                    Printer* printer = printers.searchPrinter(printerID);

                    // Check if the Printer exists
                    if (printer == nullptr)
                    {
                        cout << "Printer not found!" << endl;
                        break;
                    }

                    // 3. Check if the Printer is currently Busy
                    if (printer->status == "Busy")
                    {
                        cout << "Cannot remove a Busy Printer!" << endl;
                        break;
                    }

                    // 4. Delete the Printer from the Linked List
                    printers.deletePrinter(printerID);


                    break;
                }
                // Search for Printer
                case 3:
                {

                    // 1. Get the Printer ID
                    int printerID;

                    cout << "\nEnter Printer ID: ";
                    if (!getValidNumber(printerID))
                    {
                        cout << "\nInput ended. Exiting Program..." << endl;
                        return 0;
                    }

                    // 2. Search for the Printer in the Linked List
                    Printer* printer = printers.searchPrinter(printerID);

                    // Check if the Printer exists
                    if (printer == nullptr)
                    {
                        cout << "Printer not found!" << endl;
                        break;
                    }

                    // 3. Display the Printer information
                    cout << "\n========== Printer Information ==========" << endl;
                    cout << "\nPrinter ID: " << printer->printerID << endl;
                    cout << "Printer Name: " << printer->printerName << endl;
                    cout << "Printer Status: " << printer->status << endl;
                    cout << "Current Job ID: " << printer->currentJobID << endl;

                    cout << "\n-----------------------------" << endl;
                    break;
                }
                // Display all Printers
                case 4:
                {

                    printers.displayPrinters();
                    break;
                }
                // Set Printer Offline
                case 5:
                {
                    int printerID;

                    cout << "\nEnter Printer ID: ";
                    if (!getValidNumber(printerID))
                    {
                        cout << "\nInput ended. Exiting Program..." << endl;
                        return 0;
                    }

                    // 1. Search for the Printer in the Linked List
                    Printer* printer = printers.searchPrinter(printerID);

                    if (printer == nullptr)
                    {
                        cout << "Printer not found!" << endl;
                        break;
                    }

                    // 2. Check if the Printer is already Offline
                    if (printer->status == "Offline")
                    {
                        cout << "Printer is already Offline!" << endl;
                        break;
                    }

                    // 3. Check if the Printer is Busy
                    if (printer->status == "Busy")
                    {
                        // 4. Search for the Current Print Job in the BST
                        PrintJob* storedJob = jobTree.searchJob(printer->currentJobID);

                        if (storedJob == nullptr)
                        {
                            cout << "Current Print Job not found!" << endl;
                            break;
                        }

                        PrintJob job = *storedJob;

                        job.status = "Waiting";
                        job.printerID = 0;

                        if (!waitingJobs.enqueue(job))
                        {
                            cout << "Failed to return the Job to the Waiting Queue!" << endl;
                            break;
                        }

                        storedJob->status = "Waiting";
                        storedJob->printerID = 0;

                        cout << "Job " << job.jobID << " returned to the Waiting Queue." << endl;
                    }

                    printer->status = "Offline";
                    printer->currentJobID = 0;

                    cout << "Printer is now Offline!" << endl;
                    break;
                }
                // Set Printer Online
                case 6:
                {

                    int printerID;

                    cout << "\nEnter Printer ID: ";

                    if (!getValidNumber(printerID))
                    {
                        cout << "\nInput ended. Exiting Program..." << endl;
                        return 0;
                    }

                    // Search for the printer
                    Printer* printer = printers.searchPrinter(printerID);

                    if (printer == nullptr)
                    {
                        cout << "Printer not found!" << endl;
                    }
                    else if (printer->status != "Offline")
                    {
                        cout << "Printer is not Offline!" << endl;
                    }
                    else
                    {
                        printer->status = "Available";

                        cout << "Printer is now Online and Available." << endl;
                    }

                    break;
                }
                // Back to Main Menu
                case 7:
                {
                    
                    break;
                }
                default:
                    cout << "Invalid choice! Please try again." << endl;

                }

            } while (printerChoice != 7);

            break;
        }                                          
        // Display All Print Jobs
        case 10: 
        {

            if (jobTree.isEmpty())
            {
                cout << "\nNo print jobs available." << endl;
                break;
            }
           
            int traversalChoice;

            cout << "\nChoose Traversal Method:" << endl;
            cout << "1. Inorder Traversal" << endl;
            cout << "2. Preorder Traversal" << endl;
            cout << "\nEnter your choice: ";

            if (!getValidNumber(traversalChoice))
            {
                cout << "\nInput ended. Exiting Program..." << endl;
                return 0;
            }

            switch (traversalChoice)
            {
            case 1:
                cout << "\nPrint Jobs (Inorder Traversal):" << endl;
                jobTree.inorder();
                break;
            
            case 2:
                cout << "\nPrint Jobs (Preorder Traversal):" << endl;
                jobTree.preorder();
                break;
            
            default:
                cout << "Invalid choice! please choose 1 or 2." << endl;
            
            }
            
            break;
        }
        // Remove Cancelled Job Record
        case 11:
        {

            int jobID;

            cout << "\nEnter Job ID: ";
            if (!getValidNumber(jobID))
            {
                cout << "\nInput ended. Exiting Program..." << endl;
                return 0;
            }

            // Search for the job in the BST
            PrintJob* storedJob = jobTree.searchJob(jobID);

            if (storedJob == nullptr)
            {
                cout << "Job not found!" << endl;
            }
            else if (storedJob->status != "Cancelled")
            {
                cout << "Only Cancelled jobs can be removed!" << endl;
            }
            else
            {
                if (jobTree.deleteJob(jobID))
                {
                    cout << "Cancelled job record removed successfully." << endl;
                }
                else
                {
                    cout << "Failed to remove job record." << endl;
                }
            }

            break;
        }
            // Sort Waiting Jobs
        case 12:
        {
            PrintJob sortedJobs[MAX_JOBS];

            int count = sortWaitingJobs(waitingJobs, sortedJobs);

            if (count > 0)
            {
                cout << "\n========== Waiting Jobs Sorted by Number of Pages ==========\n";

                for (int i = 0; i < count; i++)
                {
                    cout << "\nJob ID: " << sortedJobs[i].jobID << endl;
                    cout << "File Name: " << sortedJobs[i].fileName << endl;
                    cout << "User Name: " << sortedJobs[i].userName << endl;
                    cout << "Number of Pages: " << sortedJobs[i].numberOfPages << endl;
                    cout << "Status: " << sortedJobs[i].status << endl;
                    cout << "Printer ID: " << sortedJobs[i].printerID << endl;
                    cout << "\n--------------------------------\n";
                }
            }

            break;
        }
        
        case 13:
            cout << "Exiting Program..." << endl;
            break;

        default:
            cout << "Invalid choice! Please try again." << endl;
        }


    } while (choice != 13);

    return 0;

}