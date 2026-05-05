#ifndef FRAME_H
#define FRAME_H

#include <ctime>

struct Frame {
    bool used = false;
    int pid = -1;
    int page = -1;

    bool R = false;
    bool M = false;

    time_t lastAccess = 0;
};

#endif