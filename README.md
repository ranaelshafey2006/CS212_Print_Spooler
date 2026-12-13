# Print Spooler System

A menu-driven C++ console application that simulates the management of print jobs and printers. The project demonstrates the manual implementation and integration of a Stack, Queue, Singly Linked List, and Binary Search Tree (BST), together with searching and sorting algorithms.

## Project Overview

The system manages print jobs through the following states:

- `Waiting`
- `Printing`
- `Completed`
- `Cancelled`

It also manages printers and their availability. The application is an educational simulation: it does not communicate with physical printers, and its records are stored in memory only while the program is running.

## Data Structures and Their Roles

| Data Structure | Use in the Project |
|---|---|
| **Queue** | Stores waiting print jobs and processes them in FIFO (First In, First Out) order. |
| **Stack** | Stores recently completed jobs and supports reprinting the most recently completed job (LIFO behavior). |
| **Singly Linked List** | Stores and manages printer records, including insertion, deletion, searching, and finding the first available printer. |
| **Binary Search Tree (BST)** | Stores print-job records by unique job ID and supports insertion, searching, deletion, and tree traversal. |

The project also uses:

- **BST Search** to locate a print job by its ID.
- **Optimized Bubble Sort** to display a copy of the waiting jobs in ascending order by number of pages. Sorting the copied data does not change the original Queue order.

## Main Features

- Add a print job after validating its information.
- Process the next waiting job by assigning it to the first available printer.
- Finish a current print job, mark it as completed, and store it in the Stack.
- Cancel a waiting or printing job, while preventing cancellation of jobs that are already completed or cancelled.
- Reprint the most recently completed job.
- Search for a print job by its unique ID.
- Display waiting jobs and completed jobs.
- Manage printers: add, remove, search, display, set a printer Offline, and set it Online.
- Display all print jobs using BST Inorder or Preorder traversal.
- Remove a cancelled job record from the BST.
- Sort and display waiting jobs by number of pages.
- Handle invalid input, duplicate IDs, missing records, empty structures, and unavailable printers.

## Project Structure


The repository is organized into the following folders:

```text
CS212_Print_Spooler/
│
├── README.md
│
├── Source_Code/
│   ├── JobBST.cpp
│   ├── JobBST.h
│   ├── PrintJob.h
│   ├── PrinterList.cpp
│   ├── PrinterList.h
│   ├── Queue.cpp
│   ├── Queue.h
│   ├── Sorting.cpp
│   ├── Sorting.h
│   ├── Source_Code.slnx
│   ├── Source_Code.vcxproj
│   ├── Source_Code.vcxproj.filters
│   ├── Stack.cpp
│   ├── Stack.h
│   └── main.cpp
│
├── Screenshots/
│   └── [Labeled execution screenshots]
│
├── Tests/
│   ├── BST/
│   │   ├── BST Test Cases(Testing Table)(1).pdf
│   │   └── test_bst.cpp
│   │
│   ├── Linked List/
│   │   ├── The linkedlist(1).pdf
│   │   └── test_printerList.cpp
│   │
│   ├── Main_Integration/
│   │   ├── Main and Integration Test Cases.pdf
│   │  
│   │
│   ├── Queue/
│   │   ├── Queue_Test_Cases.pdf
│   │   └── test_queue.cpp
│   │
│   ├── Sorting/
│   │   ├── Sorting_Test_Cases_Completed.pdf
│   │   └── test_sorting.cpp
│   │
│   └──Stack/
│   │   ├── Stack_Test_Cases_Results.pdf
│   │   └── test_stack.cpp
│
└── Report/
    └── Print_Spooler_System_Final_Report_Explained.pdf
```

**Note:** The `Tests` folder contains separate test programs and testing documentation for each data structure, in addition to the main integration testing document.

## Requirements

- A C++ compiler that supports **C++11 or later**.
- A terminal or command prompt.

No external libraries are required by the project.

## How to Compile

Open a terminal in the project directory that contains the `.cpp` and `.h` source files.

### Using g++ (Linux, macOS, or MinGW on Windows)

If the source files are inside a folder named `Source_Code`, run:

```bash
g++ -std=c++11 Source_Code/main.cpp Source_Code/Stack.cpp Source_Code/Queue.cpp Source_Code/PrinterList.cpp Source_Code/JobBST.cpp Source_Code/Sorting.cpp -o PrintSpooler
```

If the terminal is already inside `Source_Code`, run:

```bash
g++ -std=c++11 main.cpp Stack.cpp Queue.cpp PrinterList.cpp JobBST.cpp Sorting.cpp -o PrintSpooler
```

The compile command includes all implementation `.cpp` files because the main program uses the Stack, Queue, Printer List, BST, and Sorting modules.

## How to Run

After compiling:

- **Linux / macOS:**

  ```bash
  ./PrintSpooler
  ```

- **Windows (MinGW):**

  ```bash
  .\PrintSpooler.exe
  ```

Follow the on-screen menu and enter the number of the operation you want to perform. Choose the Exit option to close the application.

## Input Validation and Limitations

- Job IDs and printer IDs must be positive integers.
- The number of pages for a print job must be greater than zero.
- Duplicate job IDs and printer IDs are rejected.
- File names and user names must not be empty.
- A job cannot be processed when the waiting Queue is empty or no printer is available.
- A Busy printer cannot be removed.
- The application supports up to **100 stored job records** (`MAX_JOBS = 100`).
- The BST is not self-balancing, so its operations can take up to `O(n)` in the worst case.
- The application is a console-based simulation; it does not print to physical devices.
- Data is held in memory and is not saved after the application exits.

## Testing and Documentation

The repository should include the project report, labeled execution screenshots with explanations, and test evidence. The tests should cover normal operations, invalid inputs, empty structures, boundary or single-item cases, and integrated workflows across the data structures.

Refer to the **Report** and **Tests** folders for the detailed explanations, test cases, and observed results.

## Course

**CS212 – Data Structures**  
**Project:** Print Spooler System  
**Implementation Language:** C++
