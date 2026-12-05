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

    bool enqueue(const PrintJob& job);   
    bool dequeue(PrintJob& out);         
    bool front(PrintJob& out) const;     
    bool removeByID(int jobID);         

    int copyToArray(PrintJob arr[], int maxSize) const; 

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