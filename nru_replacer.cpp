#include <cstdlib>
#include "nru_replacer.h"

int NRUReplacer::selectVictim(std::vector<Frame>& frames) {
    std::vector<int> cls[4];

    bool anyR0 = false;

    for (int i = 0; i < (int)frames.size(); i++) {
        if (!frames[i].used) continue;

        int c = (frames[i].R ? 2 : 0) + (frames[i].M ? 1 : 0);
        cls[c].push_back(i);

        if (!frames[i].R)
            anyR0 = true;
    }

    if (!anyR0) {
        for (auto& f : frames)
            f.R = false;

        for (auto& c : cls)
            c.clear();

        for (int i = 0; i < (int)frames.size(); i++) {
            if (!frames[i].used) continue;

            int c = (frames[i].R ? 2 : 0) + (frames[i].M ? 1 : 0);
            cls[c].push_back(i);
        }
    }

    for (int i = 0; i < 4; i++) {
        if (!cls[i].empty())
            return cls[i][rand() % cls[i].size()];
    }

    return rand() % frames.size();
}