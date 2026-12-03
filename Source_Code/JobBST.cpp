#include <iostream>
#include"JobBST.h"


using namespace std;

//Creat Node

Node* creatNode(int id, string name, int pages)
{
	Node* newNode = new Node;

	newNode->jobID = id;
	newNode->fileName = name;
	newNode->pages = pages;

	newNode->left = nullptr;
	newNode->right = nullptr;

	return  newNode;
}

//Insert Job

Node* insertJob(Node* root, int id, string name, int pages)
{
	if (root == nullptr)
	{
		return creatNode(id, name, pages);
	}
	if (id < root->jobID)
	{
		root->left = insertJob(root->left, id, name, pages);
	}
	else if (id > root->jobID)
	{
		root->right = insertJob(root->right, id, name, pages);

	}
	else
	{
		cout << " Job ID already exists. " << "\n";
	}

	return root;
} 

//Search Job

Node* searchJob(Node* root, int id)
{
	if (root == nullptr)
	{
		return nullptr;
	}
	if (root->jobID == id)
	{
		return root;
	}
	if (id < root->jobID)
	{
		return searchJob(root->left, id);
	}
	else
	{
		return searchJob(root->right, id);
	}
}

// Display Jobs

void displayJobs(Node* root)
{
	if (root == nullptr)
	{
		return;
	}

	displayJobs(root->left);

	cout << " Job ID : " << root->jobID << "\n";
	cout << " File Name : " << root->fileName << "\n";
	cout << " Pages : " << root->pages << "\n";
	cout << " -------------------------- " << "\n";

	displayJobs(root->right);
}

//Find Minimum

Node* findMin(Node* root)
{
	if (root == nullptr)
	{
		return nullptr;
	}

	while (root->left != nullptr)
	{
		root = root->left;
	}

	return root;

}

//Delete Job

Node* deleteJob(Node* root, int id)
{
	if (root == nullptr)
	{
		return nullptr;
	}
	if (id < root->jobID)
	{
		root->left = deleteJob(root->left, id);
	}
	else if (id > root->jobID)
	{
		root->right = deleteJob(root->right, id);
	}
	else
	{
		if (root->left == nullptr)
		{
			Node* temp = root->right;
			delete root;
			return temp;
		}
		if (root->right == nullptr)
		{
			Node* temp = root->left;
			delete root;
			return temp;
		}
		Node* temp = findMin(root->right);

		root->jobID = temp->jobID;
		root->fileName = temp->fileName;
		root->pages = temp->pages;

		root->right = deleteJob(root->right, temp->jobID);
	}

	return root;
}

//Clear Tree

void clearTree(Node* root)
{
	if (root == nullptr)
	{
		return;
	}

	clearTree(root->left);
	clearTree(root->right);

	delete root;
}

