#ifndef NRUREPLACER_H
#define NRUREPLACER_H

#include <vector>
#include "frame.h"

class NRUReplacer {
public:
    int selectVictim(std::vector<Frame>& frames);
};

#endif