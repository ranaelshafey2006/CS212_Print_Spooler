#ifndef QUEUE_H
#define QUEUE_H

#include "PrintJob.h"

class JobQueue
{
public:
    JobQueue();
    ~JobQueue();
    JobQueue(const JobQueue&) = delete;
    JobQueue& operator=(const JobQueue&) = delete;

    bool isEmpty() const;
    int size() const;

    bool enqueue(const PrintJob& job);   // false if jobID < 1 or numberOfPages < 1
    bool dequeue(PrintJob& out);         // false if queue is empty
    bool front(PrintJob& out) const;     // false if queue is empty
    bool removeByID(int jobID);          // false if not found (used for Cancel)

    int copyToArray(PrintJob arr[], int maxSize) const; // returns number copied

    void displayQueue() const;

private:
    struct QueueNode
    {
        PrintJob data;
        QueueNode* next;
        QueueNode(const PrintJob& job) : data(job), next(nullptr) {}
    };

    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;
};

#endif
