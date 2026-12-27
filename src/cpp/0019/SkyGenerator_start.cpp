#include "common.h"
#include "name_compare.h"
#include "game/enemies/SkyGenerator.h"

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return sameName(lo, n.lo) && sameName(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
char *strcpy(char *, const char *);
s32 enemy_splitWords(char *, char **, s32);
void zak_gen_Machine_dispatch(void *, s32);
}

/* Layouts inferred from the 32-byte commands and the nested record scan. */
struct Input {
    u8 pad[0x54];
    s32 count, unknown;
    char (*lines)[32];
};
extern "C" {
extern Name D_006D2330;
void CurvePath_start(void *);
void SkyGeneratorPathSource_beginFirstSegment(void *);
}

/* Starts the flight path if there is one, noting whether a GOTO command makes it repeat, then requests Idle. */
extern "C" s32 SkyGenerator_start(SkyGenerator *self, void *other)
{
    if (self->capacity) {
        for (s32 i = 0; i < self->unknown_874; ++i) {
            Input *node = ((Input **)self->capacity)[i];
            for (s32 j = 0; j < node->count; ++j) {
                /* Assumes a terminated record with at most eight tokens.
                 * The parser receives 32 even though the frame reserves eight pointers. */
                char line[32];
                char *args[8];
                strcpy(line, node->lines[j]);
                if (enemy_splitWords(line, args, 32) > 0) {
                    Name key, expected;
                    Octaword_fromText(&key, args[0]);
                    expected = D_006D2330;
                    if (key == expected)
                        self->reset = true;
                }
            }
        }
        CurvePath_start((u8 *)&self->path);
        SkyGeneratorPathSource_beginFirstSegment((u8 *)self->cursor);
    }
    zak_gen_Machine_dispatch(other, 4);
    return 0;
}
