#ifndef JOBBST_H
#define JOBBST_H

#include "PrintJob.h"
#include <string>

struct Node
{
	int jobID;
	std::string fileName;
	int pages;


	Node* left;
	Node* right;
};
Node* creatNode(int id, std::string name, int pages);

Node* insertJob(Node* root, int id, std::string name, int pages);

Node* searchJob(Node* root, int id);

void displayJobs(Node* root);

Node* findMin(Node* root);

Node* deleteJob(Node* root, int id);

void clearTree(Node* root);

#endif
