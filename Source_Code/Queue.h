#ifndef QUEUE_H
#define QUEUE_H

#include "PrintJob.h"
#include <iostream>
#include <string>

struct queueNode { 
	PrintJob data;
	queueNode* next;
	queueNode(PrintJob job);
};


class jobQueue {
private:
	queueNode* frontnode;
	queueNode* rearnode;
	int count;

public:
	jobQueue();

	bool isEmpty();
	int size();

	void enqueue(PrintJob job);
	PrintJob dequeue();


	PrintJob front();

	
	void displayqueue();

	~jobQueue();
};

#endif

