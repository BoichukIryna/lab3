#ifndef FRAMEMANAGER_H
#define FRAMEMANAGER_H

#include <vector>
#include "frame.h"
#include "process.h"

class FrameManager {
public:
    std::vector<Frame> frames;

    FrameManager();

    int findFree();
    void evict(int idx, std::vector<Process>& processes);
};

#endif