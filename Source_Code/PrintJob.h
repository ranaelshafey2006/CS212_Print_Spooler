#ifndef PRINTJOB_H
#define PRINTJOB_H

#include<string>

struct PrintJob {
	int jobID;
	int numberOfPages;
	std::string fileName;
	std::string userName;
	std::string status;   // Waiting , Printing , Completed , Cancelled
	int printerID;        // 0 = no printer assigned yet
};

struct Printer {
	int printerID;      // unique printer number (starts from 1)
	std::string printerName;
	std::string status;  // Available , Offline , Busy 
	int currentJobID = 0;  // 0 = no job
};

const int MAX_JOBS = 100;   // max jobs for fixed-size arrays (used by Sorting)

#endif