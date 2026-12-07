#include "JobBST.h"
#include <iostream>
#include <sstream>
#include <string>

static int failures = 0;

static void check(const char* title, const std::string& expected, const std::string& actual)
{
    std::cout << "=== " << title << " ===\nExpected: " << expected
              << "\nActual:   " << actual << "\nResult:   ";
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

static std::string displayedIds(const JobBST& tree)
{
    std::ostringstream printed;
    auto* original = std::cout.rdbuf(printed.rdbuf());
    tree.displayJobs();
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
    JobBST tree;
    check("Empty tree: search / delete / display", "missing / false / empty",
          std::string(tree.searchJob(42) == nullptr ? "missing" : "found") + " / " +
          (tree.deleteJob(42) ? "true" : "false") + " / " + displayedIds(tree));

    tree.insertJob(makeJob(42, "first.pdf", 3));
    const PrintJob* found = tree.searchJob(42);
    const std::string job = found == nullptr ? "missing" :
        std::to_string(found->jobID) + " / " + found->fileName + " / " +
        std::to_string(found->numberOfPages);
    const std::string removed = tree.deleteJob(42) ? "true" : "false";
    check("Single job: insert / search / delete", "42 / first.pdf / 3 / true / empty",
          job + " / " + removed + " / " + displayedIds(tree));

    tree.insertJob(makeJob(50, "root.pdf", 5));
    tree.insertJob(makeJob(20, "left.pdf", 2));
    tree.insertJob(makeJob(80, "right.pdf", 8));
    tree.insertJob(makeJob(60, "successor.pdf", 6));
    check("Multiple jobs: in-order display", "20 50 60 80", displayedIds(tree));
    const PrintJob* low = tree.searchJob(20);
    const PrintJob* high = tree.searchJob(80);
    check("Boundary IDs: minimum and maximum", "20 / 80",
          (low ? std::to_string(low->jobID) : "missing") + " / " +
          (high ? std::to_string(high->jobID) : "missing"));

    const std::string duplicate = tree.insertJob(makeJob(20, "duplicate.pdf", 9)) ? "true" : "false";
    found = tree.searchJob(20);
    check("Duplicate ID", "false / 20 50 60 80 / left.pdf",
          duplicate + " / " + displayedIds(tree) + " / " + (found ? found->fileName : "missing"));

    const std::string missing = tree.searchJob(99) == nullptr ? "missing" : "found";
    const std::string invalid = tree.deleteJob(99) ? "true" : "false";
    check("Invalid ID: search and delete", "missing / false / 20 50 60 80",
          missing + " / " + invalid + " / " + displayedIds(tree));

    const std::string deleted = tree.deleteJob(50) ? "true" : "false";
    check("Delete root with two children", "true / 20 60 80 / missing",
          deleted + " / " + displayedIds(tree) + " / " +
          (tree.searchJob(50) == nullptr ? "missing" : "found"));

    const std::string deleteLow = tree.deleteJob(20) ? "true" : "false";
    const std::string deleteHigh = tree.deleteJob(80) ? "true" : "false";
    check("Delete smallest and largest jobs", "true / true / 60",
          deleteLow + " / " + deleteHigh + " / " + displayedIds(tree));

    std::cout << "Summary: " << failures << " failed out of 8 tests\n";
    return failures == 0 ? 0 : 1;
}

