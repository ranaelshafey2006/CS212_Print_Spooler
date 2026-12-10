#include "Queue.h"
#include <iostream>
using namespace std;

JobQueue::JobQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

JobQueue::~JobQueue()
{
    PrintJob tmp{};
    while (dequeue(tmp)) {}
}

int JobQueue::isEmpty() const
{
    if (frontNode == nullptr)
        return 1;
    return 0;
}

int JobQueue::size() const
{
    return count;
}

int JobQueue::enqueue(const PrintJob& job)
{
    if (job.jobID < 1 || job.numberOfPages < 1)
        return 0;

    QueueNode* newNode = new QueueNode(job);
    if (isEmpty())
        frontNode = rearNode = newNode;
    else
    {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    count++;
    return 1;
}

int JobQueue::dequeue(PrintJob& out)
{
    if (isEmpty())
        return 0;

    QueueNode* temp = frontNode;
    out = frontNode->data;
    frontNode = frontNode->next;
    if (frontNode == nullptr)
        rearNode = nullptr;
    delete temp;
    count--;
    return 1;
}

int JobQueue::front(PrintJob& out) const
{
    if (isEmpty())
        return 0;
    out = frontNode->data;
    return 1;
}

int JobQueue::removeByID(int jobID)
{
    QueueNode* current = frontNode;
    QueueNode* prev = nullptr;

    while (current != nullptr && current->data.jobID != jobID)
    {
        prev = current;
        current = current->next;
    }

    if (current == nullptr)
        return 0;

    if (prev == nullptr)
        frontNode = current->next;
    else
        prev->next = current->next;

    if (current == rearNode)
        rearNode = prev;

    delete current;
    count--;
    return 1;
}

int JobQueue::copyToArray(PrintJob arr[], int maxSize) const
{
    if (arr == nullptr || maxSize <= 0)
        return 0;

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
        cout << "No watinng print jobs! c\n";
        return;
    }
    cout << "========== Waiting print jobs ========== " << count << "\n";
    QueueNode* current = frontNode;
    int pos = 1;
    while (current != nullptr)
    {
        cout << pos << "Job ID: " << current->data.jobID << "\n";
        cout << "   File Name: "<<current->data.fileName << "\n";
        cout << " Number of Pages: " << current->data.numberOfPages << "\n";
        cout << "User Name: " << current->data.userName << "\n";
        cout << "   Status: " << current->data.status << "\n";
        if (current->next != nullptr) {
            cout << "\n---------------------------------\n\n";
            current = current->next;
        }
        
        pos++;
    }
}