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

bool JobQueue::enqueue(const PrintJob& job)
{
    if (job.jobID < 1 || job.numberOfPages < 1)
        return false;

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

bool JobQueue::removeByID(int jobID)
{
    QueueNode* current = frontNode;
    QueueNode* prev = nullptr;

    while (current != nullptr && current->data.jobID != jobID)
    {
        prev = current;
        current = current->next;
    }

    if (current == nullptr)
        return false;

    if (prev == nullptr)
        frontNode = current->next;
    else
        prev->next = current->next;

    if (current == rearNode)
        rearNode = prev;

    delete current;
    count--;
    return true;
}

int JobQueue::copyToArray(PrintJob arr[], int maxSize) const
{
    int copied = 0;
    QueueNode* current = frontNode;

    while (current != nullptr && copied < maxSize)
    {
        arr[copied] = current->data;
        copied++;
        current = current->next;
    }
    return copied;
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