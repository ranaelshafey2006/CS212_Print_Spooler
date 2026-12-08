#include "JobBST.h"
#include <iostream>
#include <sstream>
#include <string>

static int failures = 0;
static int testCount = 0;

static void showResult(const std::string& title, const std::string& expected, const std::string& actual)
{
    ++testCount;
    std::cout << "=== " << title << " ===\nExpected: " << expected
              << "\nActual:   " << actual << "\nResult:   ";
    // The test passes when the actual output matches the expected output.
    if (actual == expected)
        std::cout << "PASS\n\n";
    else
    {
        ++failures;
        std::cout << "FAIL\n\n";
    }
}

static PrintJob makeJob(int id, const std::string& name, int pages)
{
    return PrintJob{id, pages, name, "Tester", "Waiting", 0};
}

enum class Traversal { Display, Inorder, Preorder };

// JobBST::printJob must emit ID lines with the prefix used below.
static std::string traversalIds(const JobBST& tree, Traversal order)
{
    std::ostringstream printed;
    auto* original = std::cout.rdbuf(printed.rdbuf());
    if (order == Traversal::Display)
        tree.displayJobs();
    else if (order == Traversal::Inorder)
        tree.inorder();
    else
        tree.preorder();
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

static std::string treeState(const JobBST& tree)
{
    return std::to_string(tree.size()) + " / " + (tree.isEmpty() ? "true" : "false");
}

int main()
{
    JobBST tree;
    const std::string emptySearch = tree.searchJob(42) == nullptr ? "missing" : "found";
    const std::string emptyDelete = tree.deleteJob(42) ? "true" : "false";
    const std::string emptyDisplay = traversalIds(tree, Traversal::Display);
    showResult("Empty tree: search / delete / display", "missing / false / empty",
          emptySearch + " / " + emptyDelete + " / " + emptyDisplay);

    tree.insertJob(makeJob(42, "first.pdf", 3));
    const PrintJob* found = tree.searchJob(42);
    const std::string job = found == nullptr ? "missing" :
        std::to_string(found->jobID) + " / " + found->fileName + " / " +
        std::to_string(found->numberOfPages);
    const std::string removed = tree.deleteJob(42) ? "true" : "false";
    showResult("Single job: insert / search / delete", "42 / first.pdf / 3 / true / empty",
          job + " / " + removed + " / " + traversalIds(tree, Traversal::Inorder));

    tree.insertJob(makeJob(50, "root.pdf", 5));
    tree.insertJob(makeJob(20, "left.pdf", 2));
    tree.insertJob(makeJob(80, "right.pdf", 8));
    tree.insertJob(makeJob(60, "successor.pdf", 6));
    showResult("Multiple jobs: in-order display", "20 50 60 80", traversalIds(tree, Traversal::Inorder));
    const PrintJob* low = tree.searchJob(20);
    const PrintJob* high = tree.searchJob(80);
    showResult("Boundary IDs: minimum and maximum", "20 / 80",
          (low ? std::to_string(low->jobID) : "missing") + " / " +
          (high ? std::to_string(high->jobID) : "missing"));

    const std::string duplicate = tree.insertJob(makeJob(20, "duplicate.pdf", 9)) ? "true" : "false";
    found = tree.searchJob(20);
    showResult("Duplicate ID", "false / 20 50 60 80 / left.pdf",
          duplicate + " / " + traversalIds(tree, Traversal::Inorder) + " / " + (found ? found->fileName : "missing"));

    const std::string missing = tree.searchJob(99) == nullptr ? "missing" : "found";
    const std::string invalid = tree.deleteJob(99) ? "true" : "false";
    showResult("Invalid ID: search and delete", "missing / false / 20 50 60 80",
          missing + " / " + invalid + " / " + traversalIds(tree, Traversal::Inorder));

    const std::string deleted = tree.deleteJob(50) ? "true" : "false";
    showResult("Delete root with two children", "true / 20 60 80 / missing",
          deleted + " / " + traversalIds(tree, Traversal::Inorder) + " / " +
          (tree.searchJob(50) == nullptr ? "missing" : "found"));

    const std::string deleteLow = tree.deleteJob(20) ? "true" : "false";
    const std::string deleteHigh = tree.deleteJob(80) ? "true" : "false";
    showResult("Delete smallest and largest jobs", "true / true / 60",
          deleteLow + " / " + deleteHigh + " / " + traversalIds(tree, Traversal::Inorder));

    JobBST leftOnly;
    leftOnly.insertJob(makeJob(50, "root.pdf", 1));
    leftOnly.insertJob(makeJob(30, "parent.pdf", 1));
    leftOnly.insertJob(makeJob(20, "child.pdf", 1));
    const std::string leftRemoved = leftOnly.deleteJob(30) ? "true" : "false";

    JobBST rightOnly;
    rightOnly.insertJob(makeJob(50, "root.pdf", 1));
    rightOnly.insertJob(makeJob(70, "parent.pdf", 1));
    rightOnly.insertJob(makeJob(80, "child.pdf", 1));
    const std::string rightRemoved = rightOnly.deleteJob(70) ? "true" : "false";
    showResult("Delete a node with one child", "left: true / 20 50; right: true / 50 80",
          "left: " + leftRemoved + " / " + traversalIds(leftOnly, Traversal::Inorder) +
          "; right: " + rightRemoved + " / " + traversalIds(rightOnly, Traversal::Inorder));

    JobBST traversalTree;
    for (int id : {50, 20, 80, 60})
        traversalTree.insertJob(makeJob(id, "job.pdf", 1));
    showResult("Preorder traversal", "50 20 80 60", traversalIds(traversalTree, Traversal::Preorder));

    JobBST counted;
    const std::string initial = treeState(counted);
    for (int id : {50, 20, 80, 60})
        counted.insertJob(makeJob(id, "job.pdf", 1));
    const std::string afterInsert = treeState(counted);
    counted.insertJob(makeJob(20, "duplicate.pdf", 1));
    const std::string afterDuplicate = treeState(counted);
    counted.deleteJob(20);
    const std::string afterDelete = treeState(counted);
    for (int id : {50, 80, 60})
        counted.deleteJob(id);
    showResult("Size and empty state through mutations",
          "0 / true -> 4 / false -> 4 / false -> 3 / false -> 0 / true",
          initial + " -> " + afterInsert + " -> " + afterDuplicate +
          " -> " + afterDelete + " -> " + treeState(counted));

    PrintJob* editable = traversalTree.searchJob(60);
    if (editable != nullptr)
        editable->status = "Printing";
    const JobBST& readOnly = traversalTree;
    const PrintJob* updated = readOnly.searchJob(60);
    showResult("Update status through mutable search", "Printing",
          updated == nullptr ? "missing" : updated->status);

    traversalTree.clearTree();
    const std::string clearedSearch = traversalTree.searchJob(60) == nullptr ? "missing" : "found";
    showResult("Clear a populated tree", "0 / true / missing",
          treeState(traversalTree) + " / " + clearedSearch);

    JobBST sorted;
    for (int id : {1, 2, 3, 4, 5})
        sorted.insertJob(makeJob(id, "job.pdf", 1));
    showResult("Sorted insertion order", "1 2 3 4 5", traversalIds(sorted, Traversal::Inorder));

    std::cout << "Summary: " << failures << " failed out of " << testCount << " tests\n";
    return failures == 0 ? 0 : 1;
}

