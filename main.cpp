#include <iostream>
#include <ctime>
#include <cstdlib>

#include "memory_system.h"

using namespace std;

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    MemorySystem system(MemorySystem::NRU);

    const int PROC_COUNT = 5;
    const int CYCLES = 8;

    for (int i = 0; i < PROC_COUNT; i++)
        system.createProcess();

    if (system.empty()) {
        cout << "No process\n";
        return 0;
    }

    for (int i = 0; i < CYCLES; i++) {
        cout << "\nCycle " << i + 1 << endl;
        system.runRandomProcess();
    }

    system.printStats();

    return 0;
}