#include"JobBST.h"
#include <iostream>
#include <limits>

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

//Main

int main()
{
	Node* root = nullptr;

	int choice;
	int id;
	int pages;
	string name;

	do
	{
		cout << " \n======= Print Spooler BST =======\n ";
		cout << " 1. Add Print Job " << "\n";
		cout << " 2. Search Print Job " << "\n";
		cout << " 3. Display All Jobs " << "\n";
		cout << " 4. Delete Print Job " << "\n";
		cout << " 5. Exit " << "\n";

		cout << " Enter your choice : " << "\n";
		cin >> choice;

		if (!cin)
		{
			if (cin.eof())
				break;

			cin.clear();
			cin.ignore(numeric_limits < streamsize>::max(), '\n');
			choice = 0;
			cout << " Invalid input. " << "\n";
			continue;

		}

		switch (choice)
		{

		case 1:
		{
			cout << " Enter Job ID : " << "\n";
			cin >> id;

			if (!cin)
				break;

			cin.ignore(numeric_limits < streamsize>::max(), '\n');


			cout << " Enter File Name : " << "\n";
			getline(cin, name);

			cout << " Enter Number of Pages : " << "\n";
			cin >> pages;

			if (!cin)
				break;

			if (id <= 0 || pages <= 0 || name.empty())
			{
				cout << " Invalid Job Data. " << "\n";

			}
			else if (searchJob(root, id) != nullptr)
			{
				cout << " Job ID already Exists. " << "\n";
			}
			else
			{
				root = insertJob(root, id, name, pages);
				cout << " Job Added Successfully. " << "\n";
			}

			break;

		}

		case 2:
		{
			cout << " Enter Job ID : " << "\n";
			cin >> id;

			if (!cin)
				break;

			Node* result = searchJob(root, id);

			if (result != nullptr)
			{

				cout << " Job Found! " << "\n";
				cout << " Job ID : " << result->jobID << "\n";
				cout << " File Name : " << result->fileName << "\n";
				cout << " Pages : " << result->pages << "\n";
			}

			else
			{
				cout << " Job Not Found! " << " \n";

			}

			break;
		}

		case 3:
		{
			if (root == nullptr)
			{
				cout << " No Print Jobs Available. " << "\n";

			}

			else
			{
				displayJobs(root);
			}

			break;

		}
		case 4:
		{
			cout << " Enter Job ID to Delete : " << "\n";
			cin >> id;

			if (!cin)
				break;

			if (searchJob(root, id) != nullptr)
			{
				root = deleteJob(root, id);
				cout << " Job Deleted Successfully. " << "\n";
			}

			else
			{
				cout << " Job Not Found! " << "\n";
			}

			break;
		}

		case 5:
		{
			cout << " Exiting Program... " << "\n";
			break;
		}

	    default:
		{
			cout << " Invalid Choice! " << "\n";
			break;
		}

		}

	}
	while (choice != 5);

	clearTree(root);
	root = nullptr;

	return 0;
    }