#ifndef PROCESS_H
#define PROCESS_H

#include <vector>
#include <set>

struct PageTable {
    std::vector<int> map;
};

struct WorkingSet {
    std::set<int> pages;
};

struct Process {
    int id = 0;

    PageTable table;
    WorkingSet ws;

    int faults = 0;
    int accesses = 0;
    int writes = 0;

    int runs = 0;
    double wsSum = 0;
};

#endif