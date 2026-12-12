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

    int isEmpty() const;      // 1 if empty, 0 otherwise
    int size() const;

    int enqueue(const PrintJob& job);    // 1 = done, 0 = invalid jobID or numberOfPages (< 1)
    int dequeue(PrintJob& out);          // 1 = done, 0 = queue is empty
    int front(PrintJob& out) const;      // 1 = done, 0 = queue is empty
    int removeByID(int jobID);           // 1 = removed, 0 = not found (used for Cancel)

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
