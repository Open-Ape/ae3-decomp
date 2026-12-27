#include "common.h"

typedef struct { s128 lo, hi; } Name;
typedef struct { Name *first, *end, *limit; } Names;
typedef struct SHandle SHandle;
SHandle *scrollConsoles_find(const char *);
s32 SHandle_h2p(s32);
void ScrollConsole_print(void *, const char *, ...);
void std_vector_Octaword_insertAux(Names *, Name *, Name *);
extern Names D_00698100;
extern char D_007149D0;
extern const char D_007149D8[];

/* Adds a sound that is played during a film scene without regard to its place, so that it is always heard. */
void soundFilter_addDemoSound(const s128 *input)
{
    Names *names;
    Name key;
    Name *end;

    key.lo = input[0];
    key.hi = input[1];
    ScrollConsole_print((void *)SHandle_h2p((s32)scrollConsoles_find(&D_007149D0)), D_007149D8, &key);
    names = &D_00698100;
    end = names->end;
    if (end != names->limit) {
        if (end != NULL) {
            end->lo = key.lo;
            end->hi = key.hi;
        }
        names->end = end + 1;
    } else {
        std_vector_Octaword_insertAux(&D_00698100, end, &key);
    }
}
