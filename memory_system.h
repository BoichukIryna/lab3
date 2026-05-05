#ifndef MEMORYSYSTEM_H
#define MEMORYSYSTEM_H

#include <vector>

#include "frame.h"
#include "process.h"
#include "frame_manager.h"
#include "nru_replacer.h"

class MemorySystem {
public:
    enum Policy { RANDOM, NRU };

    std::vector<Process> processes;

    MemorySystem(Policy p);

    void createProcess();
    void runRandomProcess();
    void printStats();

    bool empty() const;

private:
    Policy policy;

    FrameManager frameManager;
    NRUReplacer replacer;

    void handleFault(int pid, int page);
};

#endif