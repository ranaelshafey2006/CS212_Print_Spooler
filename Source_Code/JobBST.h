#ifndef JOBBST_H
#define JOBBST_H

#include "PrintJob.h"
#include <cstddef>

class JobBST
{
public:
    JobBST() = default;
    ~JobBST();
    JobBST(const JobBST&) = delete;
    JobBST& operator=(const JobBST&) = delete;

    bool insertJob(const PrintJob& job);
    const PrintJob* searchJob(int id) const;
    PrintJob* searchJob(int id);
    bool deleteJob(int id);
    void displayJobs() const;
    void inorder() const;
    void preorder() const;
    void clearTree();
    std::size_t size() const;
    bool isEmpty() const;

private:
    struct BSTNode
    {
        PrintJob job;
        BSTNode* left = nullptr;
        BSTNode* right = nullptr;
    };

    BSTNode* root = nullptr;
    std::size_t jobCount = 0;

    static BSTNode* findMin(BSTNode* node);
    static bool deleteJob(BSTNode*& node, int id);
    static void printJob(const PrintJob& job);
    static void inorder(const BSTNode* node);
    static void preorder(const BSTNode* node);
    static void clearTree(BSTNode* node);
};

#endif
