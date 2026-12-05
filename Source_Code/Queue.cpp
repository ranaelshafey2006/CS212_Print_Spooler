#include "Queue.h"
#include <iostream>
using namespace std;

JobQueue::JobQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

JobQueue::~JobQueue()
{
    PrintJob tmp{};
    while (dequeue(tmp)) {}
}

bool JobQueue::isEmpty() const
{
    return frontNode == nullptr;
}

int JobQueue::size() const
{
    return count;
}

bool JobQueue::enqueue(PrintJob job)
{
    if (job.jobID < 1 || job.numberOfPages < 1)
        return false;

    if (job.status == "")
        job.status = "Waiting";

    QueueNode* newNode = new QueueNode(job);
    if (isEmpty())
        frontNode = rearNode = newNode;
    else
    {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    count++;
    return true;
}

bool JobQueue::dequeue(PrintJob& out)
{
    if (isEmpty())
        return false;

    QueueNode* temp = frontNode;
    out = frontNode->data;
    frontNode = frontNode->next;
    if (frontNode == nullptr)
        rearNode = nullptr;
    delete temp;
    count--;
    return true;
}

bool JobQueue::front(PrintJob& out) const
{
    if (isEmpty())
        return false;
    out = frontNode->data;
    return true;
}

void JobQueue::displayQueue() const
{
    if (isEmpty())
    {
        cout << "Queue is empty, nothing to display.\n";
        return;
    }
    cout << "Waiting print jobs: " << count << "\n";
    QueueNode* current = frontNode;
    int pos = 1;
    while (current != nullptr)
    {
        cout << pos << ") ID: " << current->data.jobID << "\n";
        cout << "   File: " << current->data.fileName << "\n";
        cout << "   Pages: " << current->data.numberOfPages << "\n";
        cout << "   Status: " << current->data.status << "\n";
        current = current->next;
        pos++;
    }
}