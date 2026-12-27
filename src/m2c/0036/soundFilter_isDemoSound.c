#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Key;

typedef struct {
    Key *start;
    Key *finish;
} KeyVec;

extern KeyVec D_00698110;
extern u8 D_007149D0[];
extern u8 D_00714A70[];
extern Key *std_find_Octaword(Key *first, Key *last, Key *val, s32 tag);
extern s32 scrollConsoles_find(void *);
extern s32 SHandle_h2p(s32);
extern s32 ScrollConsole_print(s32, void *, Key *);
extern KeyVec D_00698100;
extern u8 D_00714A38[];



/* Tells whether a film scene wants this sound to be heard regardless of the distance. */
s32 soundFilter_isDemoSound(Key *arg)
{
    Key key = *arg;
    s32 found;

    if (D_00698100.start == D_00698100.finish)
        return 0;
    found = std_find_Octaword(D_00698100.start, D_00698100.finish, &key, 0) != D_00698100.finish;
    if (found)
        ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_007149D0)), D_00714A38, &key);
    return found;
}
