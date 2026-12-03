#include "JobBST.h"

#include <iostream>

JobBST::~JobBST()
{
    clearTree();
}

bool JobBST::insertJob(const PrintJob& job)
{
    BSTNode** link = &root;
    while (*link != nullptr)
    {
        const int currentId = (*link)->job.jobID;
        if (job.jobID == currentId)
        {
            return false;
        }
        link = job.jobID < currentId ? &(*link)->left : &(*link)->right;
    }

    *link = new BSTNode{job};
    ++jobCount;
    return true;
}

const PrintJob* JobBST::searchJob(int id) const
{
    const BSTNode* node = root;
    while (node != nullptr)
    {
        if (id == node->job.jobID)
        {
            return &node->job;
        }
        node = id < node->job.jobID ? node->left : node->right;
    }
    return nullptr;
}

PrintJob* JobBST::searchJob(int id)
{
    BSTNode* node = root;
    while (node != nullptr)
    {
        if (id == node->job.jobID)
        {
            return &node->job;
        }
        node = id < node->job.jobID ? node->left : node->right;
    }
    return nullptr;
}

void JobBST::displayJobs() const
{
    inorder();
}

void JobBST::inorder() const
{
    inorder(root);
}

void JobBST::preorder() const
{
    preorder(root);
}

void JobBST::printJob(const PrintJob& job)
{
    std::cout << " Job ID : " << job.jobID << '\n'
              << " File Name : " << job.fileName << '\n'
              << " Pages : " << job.numberOfPages << '\n'
              << " User Name : " << job.userName << '\n'
              << " Status : " << job.status << '\n'
              << " Printer ID : " << job.printerID << '\n'
              << " -------------------------- \n";
}

void JobBST::inorder(const BSTNode* node)
{
    if (node == nullptr)
    {
        return;
    }
    inorder(node->left);
    printJob(node->job);
    inorder(node->right);
}

void JobBST::preorder(const BSTNode* node)
{
    if (node == nullptr)
    {
        return;
    }
    printJob(node->job);
    preorder(node->left);
    preorder(node->right);
}

JobBST::BSTNode* JobBST::findMin(BSTNode* node)
{
    while (node->left != nullptr)
    {
        node = node->left;
    }
    return node;
}

bool JobBST::deleteJob(int id)
{
    if (!deleteJob(root, id))
    {
        return false;
    }
    --jobCount;
    return true;
}

bool JobBST::deleteJob(BSTNode*& node, int id)
{
    if (node == nullptr)
    {
        return false;
    }
    if (id < node->job.jobID)
    {
        return deleteJob(node->left, id);
    }
    if (id > node->job.jobID)
    {
        return deleteJob(node->right, id);
    }

    if (node->left != nullptr && node->right != nullptr)
    {
        const PrintJob successor = findMin(node->right)->job;
        node->job = successor;
        return deleteJob(node->right, successor.jobID);
    }

    BSTNode* removed = node;
    node = node->left != nullptr ? node->left : node->right;
    delete removed;
    return true;
}

void JobBST::clearTree()
{
    clearTree(root);
    root = nullptr;
    jobCount = 0;
}

void JobBST::clearTree(BSTNode* node)
{
    if (node == nullptr)
    {
        return;
    }
    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

std::size_t JobBST::size() const
{
    return jobCount;
}

bool JobBST::isEmpty() const
{
    return jobCount == 0;
}
