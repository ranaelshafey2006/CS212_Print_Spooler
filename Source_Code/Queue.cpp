#include"Queue.h"
using namespace std;

queueNode::queueNode(PrintJob job) {
	data = job;
	next = nullptr;
}

jobQueue::jobQueue() {
	frontnode = nullptr;
	rearnode = nullptr;
	count = 0;
}

bool jobQueue::isEmpty() {
	return (frontnode == nullptr);
}

int jobQueue::size() {
	return count;
}

void jobQueue::enqueue(PrintJob job) {
	if (job.status == "") {
		job.status = "Waiting";
	}
	queueNode* newnode = new queueNode(job);
	if (isEmpty()) {
		frontnode = rearnode = newnode;
	}
	else {
		rearnode->next = newnode;
		rearnode = newnode;
	}
	count++;
}


PrintJob jobQueue::dequeue() {
	if (isEmpty()) {
		cout << "queue is empty there is nothing to dequeue.";
		return PrintJob{};
	}
	queueNode* temp = frontnode;
	PrintJob deletedjob = frontnode->data;
	frontnode = frontnode->next;
	if (frontnode == nullptr) {
		rearnode = nullptr;
	}
	delete temp;
	count--;
	return deletedjob;
}

PrintJob jobQueue::front() {
	if (isEmpty()) {
		cout << "queue is empty  \n ";
		return PrintJob{};
	}
	return frontnode->data;
}


void jobQueue::displayqueue() {
	if (isEmpty()) {
		cout << "queue is empty there is nothing to display";
		return;
	}
	cout << "waiting print jobs :  " << count << "\n";
	queueNode* current = frontnode;
	int pos = 1;
	while (current != nullptr) {
		cout << pos << "id: " << current->data.jobID << "\n";
		cout << " filename : " << current->data.fileName << "\n";
		cout << " Pages: " << current->data.numberOfPages << "\n";
		cout << " Status: " << current->data.status << "\n";
		current = current->next;
		pos++;
	}
}

jobQueue::~jobQueue() {
	while (!isEmpty()) {
		dequeue();
	}
}