/* matching device: the division uses -mno-check-zero-division. */
#include "common.h"

/* The range endpoints use 32-byte names. Each table element spans 64 bytes. */
struct Name { u128 lo, hi; };
struct ScoreEntry { u8 data[64]; };

extern "C" {
extern const Name D_006E49B0, D_006E49D0;
extern ScoreEntry *D_00691FD8;
s32 func_00290EC4(const Name &);
void *func_00235824(ScoreEntry *);
s32 func_002358C4(ScoreEntry *, void *);
}

extern "C" s32 func_00221A40()
{
    s32 score = 0;
    s32 first = func_00290EC4(Name(D_006E49B0));
    s32 last = func_00290EC4(Name(D_006E49D0));
    for (s32 i = first; i <= last; ++i) {
        ScoreEntry *entry = &D_00691FD8[i];
        void *item = func_00235824(entry);
        if (item)
            score += 3 - func_002358C4(entry, item);
    }
    return (score * 10) / ((last - first + 1) * 3);
}
