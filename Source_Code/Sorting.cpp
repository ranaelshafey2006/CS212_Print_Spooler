#include "Sorting.h"
#include <iostream>
using namespace std;

int sortWaitingJobs(const JobQueue& queue, PrintJob arr[]) {

	//copy jobs from Queue to Array
	int n = queue.copyToArray(arr, MAX_JOBS);

	if (n == 0) {

		cout << "No waiting print jobs to sort!\n\n";
		return 0;
	}

	//Bubble sort based on number of pages
	for (int i = 0; i < n - 1; i++) {

		bool swapped = false;

		for (int j = 0; j < n - i - 1; j++) {

			if (arr[j].numberOfPages > arr[j + 1].numberOfPages) {

				PrintJob temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;

				swapped = true;
			}
		}

		if (!swapped)
			break;
	}

	return n;
}