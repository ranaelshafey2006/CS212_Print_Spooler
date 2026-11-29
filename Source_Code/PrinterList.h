#ifndef PRINTERLIST_H
#define PRINTERLIST_H

#include "PrintJob.h"
class printerList {
        struct printer
    {
        int data;
        printer* next;
    };
public:
    void insertBeginning(printer*& head, int value);
    void insertEnd(printer*& head, int value);
    void insertPosition(printer*& head, int value, int position);
    void deleteBeginning(printer*& head);
    void deleteEnd(printer*& head);
    void deletePosition(printer* head, int position);
    void display(printer* head);
};
#endif