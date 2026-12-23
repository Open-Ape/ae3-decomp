#include "common.h"
#include "m2c_macros.h"

struct Entry *entities_find_0020B130(const void *);
void Octaword_fromText(void *, void *);
#include <stdio.h>
extern const char D_006C08D0[];

struct Entry *func_0047EB04(s32 arg0) {
    struct {
        s128 key[2];
        char name[32];
    } local;

    sprintf(local.name, D_006C08D0, arg0);
    Octaword_fromText(local.key, local.name);
    return entities_find_0020B130(local.key);
}
