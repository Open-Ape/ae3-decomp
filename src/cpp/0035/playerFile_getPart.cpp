#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { char s[2]; } Suffix;
extern "C" const Suffix D_00713240;
extern s8 D_007422A8;
extern Name D_007422B0;
extern "C" char *strtok(char *, const char *);

extern "C" char *playerFile_getPart(const Name *name, u32 pos)
{
    Suffix suffix = D_00713240;
    Name copy;

    if (!D_007422A8)
        D_007422A8 = 1;
    copy = *name;
    D_007422B0 = copy;
    if (pos >= 32)
        pos = 31;
    return strtok((char *)&D_007422B0 + pos, suffix.s);
}
