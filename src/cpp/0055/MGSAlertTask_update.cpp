#include "common.h"

struct Name {
    s128 a, b;
    Name() : a(0), b(0) {}
};
struct Entry { Name name; s32 id; };
extern "C" {
extern s8 D_0072D4C8;
extern Entry D_00772780;
extern s32 D_00772774;
}

/* At the start of each frame, forgets the reports of the last one, before guards and cameras report again. */
extern "C" void MGSAlertTask_update()
{
    if (!D_0072D4C8) {
        D_00772780.name = Name();
        D_00772780.id = -1;
        D_0072D4C8 = 1;
    }
    D_00772774 = 0;
}
