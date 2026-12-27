#include "common.h"
#include "name_compare.h"

struct Name {
    u128 lo, hi;

    bool operator==(const Name &other) const { return sameName(lo, other.lo) && sameName(hi, other.hi); }
};

enum State { Running, Waiting, Finished };

/* A list of sixteen named steps. A loop repeats the steps between loopStart and loopEnd. */
struct Script {
    u8 pad[0x28];
    s32 step;
    s32 state;
    const Name *lines[16];
    u8 entries[0x400];
    u8 looping;
    s32 loopCount;
    s32 loopStart;
    s32 loopEnd;
    void *target;
    s32 wait;

    s32 loop()
    {
        s32 jumped = 0;
        if (looping && (loopCount > 0 || loopCount == -1) && loopEnd == step) {
            loopCount -= loopCount > 0;
            if (loopCount) {
                step = loopStart;
                jumped = 1;
            } else {
                looping = 0;
                loopEnd = 0;
                loopStart = 0;
                loopCount = 0;
            }
        }
        return jumped;
    }
};

extern "C" {
extern const char D_0071CE00[], D_0071CE08[];
Name Octaword_fromText(const char *) throw();
s32 TrapBlut_runLine(Script **, s32);
}

/* Once per frame: carries out the next line of the command list or waits, and returns whether the list is still running. */
extern "C" s32 TrapBlut_update(Script **self)
{
    if ((*self)->state == Finished)
        return 0;
    switch ((*self)->state) {
    case Running: {
        const Name *line = (*self)->lines[(*self)->step];
        if (*line == Octaword_fromText(D_0071CE00)) {
            (*self)->state = Finished;
        } else if (*line == Octaword_fromText(D_0071CE08)) {
        } else if ((*self)->target) {
            TrapBlut_runLine(self, (*self)->step);
        }
        break;
    }
    case Waiting:
        if (--(*self)->wait <= 0)
            (*self)->state = Running;
        return (*self)->state != Finished;
    case Finished:
        return 0;
    }
    Script *script = *self;
    if (!script->loop())
        script->step++;
    if ((*self)->step >= 16)
        (*self)->state = Finished;
    return (*self)->state != Finished;
}
