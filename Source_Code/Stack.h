#ifndef STACK_H
#define STACK_H

#include "PrintJob.h"

class JobStack {
private:

	struct Node {
		PrintJob data;
		Node* next;
	};

	Node* top;
	int count;


public:

	JobStack();
	~JobStack();
	JobStack(const JobStack&) = delete;
	JobStack& operator=(const JobStack&) = delete;
	bool isEmpty() const;
	void push(const PrintJob& job);       
	void pop(PrintJob& removedJob);       // check isEmpty() first
	bool peek(PrintJob& job) const;       // check isEmpty() first
	int size() const;
	void display() const;                 // latest first
	
}; 
#endif

