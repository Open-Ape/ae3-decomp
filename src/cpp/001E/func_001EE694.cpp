#include "common.h"

struct It {
    s32 *p;
    It() {}
    It(s32 *q) : p(q) {}
    bool operator!=(const It &o) const { return p != o.p; }
    It &operator++() { ++p; return *this; }
    s32 &operator*() const { return *p; }
};
struct Vec { s32 *begin; s32 *end; };

extern "C" {
extern Vec D_0063F980;
void func_001EDFB0(s32);

void func_001EE694(void)
{
    for (It it(D_0063F980.begin); it != It(D_0063F980.end); ++it) {
        func_001EDFB0(*it);
    }
}
}
