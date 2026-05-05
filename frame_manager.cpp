#include "frame_manager.h"
#include "config.h"

FrameManager::FrameManager() {
    frames.assign(FRAME_COUNT, Frame());
}

int FrameManager::findFree() {
    for (int i = 0; i < FRAME_COUNT; i++)
        if (!frames[i].used)
            return i;
    return -1;
}

void FrameManager::evict(int idx, std::vector<Process>& processes) {
    Frame& f = frames[idx];

    if (f.pid != -1 && f.page != -1) {
        processes[f.pid].table.map[f.page] = -1;

        if (f.M) {
            processes[f.pid].writes++;
            f.M = false;
        }
    }
}