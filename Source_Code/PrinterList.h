#ifndef PRINTERLIST_H
#define PRINTERLIST_H
#include "PrintJob.h"
class PrinterList {
public:
    PrinterList();
    ~PrinterList();
    PrinterList(const PrinterList&) = delete;
    PrinterList& operator=(const PrinterList&) = delete;
    bool insertPrinter(const Printer& p);
    bool deletePrinter(int printerID);
    Printer* searchPrinter(int printerID);
    Printer* getFirstAvailable();
    void displayPrinters() const;
    int size()const;
    bool isEmpty() const;

private:
    struct PrinterNode {
        Printer data;
        PrinterNode* next;
    };
    PrinterNode* head;
    int count;
};
#endif