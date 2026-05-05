#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

#include "memory_system.h"
#include "config.h"

using namespace std;

MemorySystem::MemorySystem(Policy p) : policy(p) {}

bool MemorySystem::empty() const {
    return processes.empty();
}

void MemorySystem::createProcess() {
    if (processes.size() >= MAX_PROCESSES) return;

    Process pr;
    pr.id = processes.size();
    pr.table.map.assign(VIRTUAL_PAGES, -1);

    processes.push_back(pr);
}

void MemorySystem::runRandomProcess() {
    int pid = rand() % processes.size();
    Process& p = processes[pid];

    for (int i = 0; i < VIRTUAL_PAGES; i++) {

        int page;

        if (!p.ws.pages.empty() && rand() % 100 < 90) {
            auto it = p.ws.pages.begin();
            advance(it, rand() % p.ws.pages.size());
            page = *it;
        } else {
            page = rand() % VIRTUAL_PAGES;
        }

        bool write = rand() % 100 < 20;
        int addr = page * PAGE_SIZE;

        if (p.table.map[page] == -1)
            handleFault(pid, page);

        cout << "Process " << pid + 1
             << (write ? " write " : " read ")
             << addr << endl;

        p.accesses++;
        p.ws.pages.insert(page);

        int f = p.table.map[page];

        frameManager.frames[f].R = true;
        frameManager.frames[f].lastAccess = time(nullptr);

        if (write)
            frameManager.frames[f].M = true;
    }

    p.wsSum += p.ws.pages.size();
    p.runs++;

    if (!p.ws.pages.empty()) {
        auto it = p.ws.pages.begin();
        advance(it, rand() % p.ws.pages.size());
        p.ws.pages.erase(it);
    }

    p.ws.pages.insert(rand() % VIRTUAL_PAGES);
}

void MemorySystem::handleFault(int pid, int page) {
    Process& p = processes[pid];

    int frame = frameManager.findFree();

    if (frame == -1) {
        frame = (policy == NRU)
            ? replacer.selectVictim(frameManager.frames)
            : rand() % FRAME_COUNT;

        frameManager.evict(frame, processes);

        cout << "Page fault -> replace frame " << frame << endl;
    } else {
        cout << "Page fault -> free frame " << frame << endl;
    }

    p.table.map[page] = frame;

    frameManager.frames[frame].used = true;
    frameManager.frames[frame].pid = pid;
    frameManager.frames[frame].page = page;

    p.faults++;
}

void MemorySystem::printStats() {
    for (const auto& p : processes) {
        cout << "\nProcess " << p.id + 1 << endl;
        cout << "Accesses: " << p.accesses << endl;
        cout << "Page faults: " << p.faults << endl;
        cout << "Disk writes: " << p.writes << endl;

        double avg = p.runs ? p.wsSum / p.runs : 0;
        cout << "Avg WS: " << avg << endl;
    }
}