#include "JobBST.h"
#include <iostream>
#include <sstream>
#include <string>

int failures = 0;

void check(const char* title, const std::string& expected, const std::string& actual)
{
    std::cout << "=== " << title << " ===\n"
              << "Expected: " << expected << "\nActual:   " << actual << '\n';
    if (actual == expected)
        std::cout << "Result:   PASS\n\n";
    else
    {
        ++failures;
        std::cout << "Result:   FAIL\n\n";
    }
}

std::string jobId(const Node* node)
{
    return node == nullptr ? "missing" : std::to_string(node->jobID);
}

std::string displayedIds(Node* root)
{
    std::ostringstream printed;
    std::streambuf* original = std::cout.rdbuf(printed.rdbuf());
    displayJobs(root);
    std::cout.rdbuf(original);

    std::string ids;
    std::string line;
    std::istringstream lines(printed.str());
    const std::string prefix = " Job ID : ";
    while (std::getline(lines, line))
    {
        if (line.compare(0, prefix.size(), prefix) == 0)
        {
            if (!ids.empty())
                ids += " ";
            ids += line.substr(prefix.size());
        }
    }
    return ids.empty() ? "empty" : ids;
}

int main()
{
    Node* root = nullptr;
    root = deleteJob(root, 42);
    check("Empty tree: search / delete / display", "missing / missing / empty",
          jobId(searchJob(root, 42)) + " / " + jobId(root) + " / " + displayedIds(root));

    root = insertJob(root, 42, "first.pdf", 3);
    const Node* found = searchJob(root, 42);
    const std::string foundJob = found == nullptr ? "missing" :
        jobId(found) + " / " + found->fileName + " / " + std::to_string(found->pages);
    root = deleteJob(root, 42);
    check("Single job: insert / find / delete", "42 / first.pdf / 3 / empty",
          foundJob + " / " + displayedIds(root));

    root = insertJob(root, 50, "root.pdf", 5);
    root = insertJob(root, 20, "left.pdf", 2);
    root = insertJob(root, 80, "right.pdf", 8);
    root = insertJob(root, 60, "successor.pdf", 6);
    check("Multiple jobs: in-order display", "20 50 60 80", displayedIds(root));
    check("Boundary IDs: minimum and maximum", "20 / 80",
          jobId(findMin(root)) + " / " + jobId(searchJob(root, 80)));

    std::ostringstream duplicate;
    std::streambuf* original = std::cout.rdbuf(duplicate.rdbuf());
    root = insertJob(root, 20, "duplicate.pdf", 9);
    std::cout.rdbuf(original);
    found = searchJob(root, 20);
    const std::string filename = found == nullptr ? "missing" : found->fileName;
    const std::string duplicateNotice = duplicate.str().find("Job ID already exists.") == std::string::npos ?
        "no warning" : "duplicate warning";
    check("Duplicate ID", "duplicate warning / 20 50 60 80 / left.pdf",
          duplicateNotice + " / " + displayedIds(root) + " / " + filename);

    root = deleteJob(root, 99);
    check("Invalid ID: search and delete", "missing / 20 50 60 80",
          jobId(searchJob(root, 99)) + " / " + displayedIds(root));

    root = deleteJob(root, 50);
    check("Delete root with two children", "60 / 20 60 80 / missing",
          jobId(root) + " / " + displayedIds(root) + " / " + jobId(searchJob(root, 50)));

    root = deleteJob(root, 20);
    root = deleteJob(root, 80);
    check("Delete smallest and largest jobs", "60", displayedIds(root));

    clearTree(root);
    std::cout << "Summary: " << failures << " failed out of 8 tests\n";
    return failures == 0 ? 0 : 1;
}

