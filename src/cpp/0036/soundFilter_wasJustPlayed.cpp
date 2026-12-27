#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
    bool operator!=(const Name &o) const { return !(*this == o); }
};

struct NameVec {
    Name *_M_start;
    Name *_M_finish;
    Name *_M_end_of_storage;
};

extern "C" {
extern NameVec D_00698120[];
extern Name D_00714BC0;
}

static inline bool Ne(Name *a, Name *b) { if (a == b) return false; return true; }
/* Tells whether the same sound was started within the last seven frames; the play functions then skip it. The radar
 * sound may always repeat. */
extern "C" bool soundFilter_wasJustPlayed(Name n)
{
    s32 i;
    for (i = 0; i < 7; i++) {
        Name *p;
        for (p = D_00698120[i]._M_start; Ne(p, D_00698120[i]._M_finish); p++) {
            if (n == *p) {
                Name none = D_00714BC0;
                return *p != none;
            }
        }
    }
    return false;
}
