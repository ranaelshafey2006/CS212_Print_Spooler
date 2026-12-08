#include <iostream>
#include <string>
#include "Queue.h"
using namespace std;

PrintJob makeJob(int id, int pages) {
    PrintJob j{};
    j.jobID = id;
    j.numberOfPages = pages;
    j.fileName = "file.pdf";
    j.userName = "Tester";
    j.status = "Waiting";
    j.printerID = 0;
    return j;
}

void title(const string& t) {
    cout << "\n=== " << t << " ===" << endl;
}

void show(const string& what, int expected, int actual) {
    cout << what << " | expected: " << expected << " | actual: " << actual
        << " | " << (expected == actual ? "PASS" : "FAIL") << endl;
}

void pause() {
    cout << "\n(screenshot now, then press Enter)";
    cin.get();
}

int main() {
    JobQueue q;
    PrintJob out{};
    PrintJob arr[MAX_JOBS];

    title("Test 1: empty queue");
    show("isEmpty", 1, q.isEmpty());
    show("size", 0, q.size());
    show("dequeue on empty", 0, q.dequeue(out));
    show("front on empty", 0, q.front(out));
    show("removeByID(5) on empty", 0, q.removeByID(5));
    show("copyToArray on empty", 0, q.copyToArray(arr, MAX_JOBS));
    q.displayQueue();
    pause();

    title("Test 2: invalid jobs are rejected");
    show("enqueue jobID = 0", 0, q.enqueue(makeJob(0, 5)));
    show("enqueue jobID = -3", 0, q.enqueue(makeJob(-3, 5)));
    show("enqueue pages = 0", 0, q.enqueue(makeJob(1, 0)));
    show("enqueue pages = -2", 0, q.enqueue(makeJob(1, -2)));
    show("size after invalid jobs", 0, q.size());
    pause();

    title("Test 3: single job (add then remove)");
    show("enqueue job 1", 1, q.enqueue(makeJob(1, 5)));
    show("size", 1, q.size());
    show("isEmpty", 0, q.isEmpty());
    q.front(out);
    show("front jobID", 1, out.jobID);
    show("size after front (not removed)", 1, q.size());
    q.dequeue(out);
    show("dequeued jobID", 1, out.jobID);
    show("isEmpty after dequeue", 1, q.isEmpty());
    pause();

    title("Test 4: FIFO order with 3 jobs");
    q.enqueue(makeJob(1, 5));
    q.enqueue(makeJob(2, 3));
    q.enqueue(makeJob(3, 8));
    show("size", 3, q.size());
    q.dequeue(out);
    show("first out jobID", 1, out.jobID);
    q.dequeue(out);
    show("second out jobID", 2, out.jobID);
    q.dequeue(out);
    show("third out jobID", 3, out.jobID);
    show("isEmpty after all dequeued", 1, q.isEmpty());
    pause();

    title("Test 5: enqueue after the queue became empty");
    show("enqueue job 10", 1, q.enqueue(makeJob(10, 2)));
    show("enqueue job 11", 1, q.enqueue(makeJob(11, 2)));
    show("size", 2, q.size());
    q.dequeue(out);
    show("first out jobID", 10, out.jobID);
    q.dequeue(out);
    show("second out jobID", 11, out.jobID);
    pause();

    title("Test 6: removeByID first / middle / last");
    for (int i = 1; i <= 5; i++) q.enqueue(makeJob(i, 1));
    show("remove first (1)", 1, q.removeByID(1));
    q.front(out);
    show("new front jobID", 2, out.jobID);
    show("remove middle (3)", 1, q.removeByID(3));
    show("remove last (5)", 1, q.removeByID(5));
    show("size", 2, q.size());
    int n = q.copyToArray(arr, MAX_JOBS);
    show("remaining[0] jobID", 2, arr[0].jobID);
    show("remaining[1] jobID", 4, arr[1].jobID);
    show("enqueue job 9 after removing last", 1, q.enqueue(makeJob(9, 1)));
    n = q.copyToArray(arr, MAX_JOBS);
    show("last jobID is now 9", 9, arr[n - 1].jobID);
    pause();

    title("Test 7: removeByID only element / missing ID");
    show("remove missing ID 77", 0, q.removeByID(77));
    show("size unchanged", 3, q.size());
    q.removeByID(2);
    q.removeByID(4);
    show("remove the only left (9)", 1, q.removeByID(9));
    show("isEmpty", 1, q.isEmpty());
    show("enqueue after emptying by remove", 1, q.enqueue(makeJob(20, 4)));
    q.front(out);
    show("front jobID", 20, out.jobID);
    q.dequeue(out);
    pause();

    title("Test 8: copyToArray");
    q.enqueue(makeJob(1, 1));
    q.enqueue(makeJob(2, 2));
    q.enqueue(makeJob(3, 3));
    n = q.copyToArray(arr, MAX_JOBS);
    show("copied count", 3, n);
    show("arr[0] jobID", 1, arr[0].jobID);
    show("arr[2] jobID", 3, arr[2].jobID);
    show("queue size unchanged", 3, q.size());
    show("maxSize = 2 copies only", 2, q.copyToArray(arr, 2));
    pause();

    title("Test 9: displayQueue with 3 jobs");
    q.displayQueue();
    pause();

    return 0;
}