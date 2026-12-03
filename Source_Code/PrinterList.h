#ifndef PRINTERLIST_H
#define PRINTERLIST_H

#include "PrintJob.h"
class printerList {
    struct printer {
        int id;
        printer* next;
    };
public:
    void insertprinter();
    void deleteprinter();
    void searchprinter();
    void displayprinter();
};
#endif