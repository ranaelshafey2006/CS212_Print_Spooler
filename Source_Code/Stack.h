#ifndef STACK_H
#define STACK_H

#include "PrintJob.h"

class JobStack {
private:

	struct Node {
		PrintJob data;
		Node* next = nullptr;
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
	bool peek(PrintJob& job) const;       // false if empty
	int size() const;
	void display() const;                 // latest first
	
}; 
#endif

