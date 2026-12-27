#include "common.h"

struct Name {
    s128 a, b;
};

extern "C" {
extern s32 D_00696C80;
extern const char D_00707E60[];
int snprintf(char *, unsigned int, const char *, ...);
Name Octaword_fromText(const char *) throw();
s32 ActionSequences_find(s32, const Name &);
}

extern "C" s32 monkeyPath_find(s32 x, s32 y, const char *name)
{
    char buf[32];

    if (name == 0) {
        snprintf(buf, sizeof(buf), D_00707E60, y, x);
        return ActionSequences_find(D_00696C80, Octaword_fromText(buf));
    }
    if (*name == '\0')
        return 0;
    return ActionSequences_find(D_00696C80, Octaword_fromText(name));
}
