#include "common.h"
#include "name_compare.h"
#include "game/models/AnimSequences.h"

struct Name {
    u128 a, b;
};

struct Slot { AnimSequences *object; s32 references; };
struct Descriptor { s32 a, b; };
struct Manager {
    u8 pad[0x18];
    Slot first[64];
    s32 firstCount;
    Slot second[64];
    s32 secondCount;
    u8 pad420[0x1328 - 0x420];
    Descriptor descriptors[];
};

extern "C" {
extern Manager D_0063DD10;
extern const char D_006D09B0[];
extern const u8 D_006AA900[];
int snprintf(char *, u32, const char *, ...);
s32 enemy_System_findAnimTableIndex(Manager *, const char *);
void *_Znwj(u32);
void AnimSequences_construct(AnimSequences *, const Name *, s32, s32, const u8 *, s32);
}

/* Reuses or creates a named set of enemy animation sequences during initialization, returning null if unavailable. */
extern "C" AnimSequences *enemy_System_acquireAnimSequences(const Name *name, u8 flag)
{
    /* matching device: preserve the incoming name during the search. */
    register const Name *key asm("s4") = name;
    for (s32 i = 0; i < 64; ++i) {
        AnimSequences *object = D_0063DD10.first[i].object;
        if (!object)
            continue;
        /* matching device: keep the result of both packed comparisons in t3. */
        register s32 match asm("t3") = sameName(object->lo, key->a) && sameName(object->hi, key->b);
        /* matching device: test the low byte in t7. */
        register u8 equal asm("t7") = match;
        if (equal) {
            ++D_0063DD10.first[i].references;
            return object;
        }
    }

    if (D_0063DD10.firstCount >= 64)
        return 0;

    char path[64];
    snprintf(path, sizeof(path), D_006D09B0, (const char *)key);
    s32 index = enemy_System_findAnimTableIndex(&D_0063DD10, path);
    if (index < 0)
        return 0;

    for (s32 i = 0; i < 64; ++i) {
        if (!D_0063DD10.first[i].object) {
            ++D_0063DD10.firstCount;
            AnimSequences *object = (AnimSequences *)_Znwj(sizeof(AnimSequences));
            AnimSequences_construct(object, key, D_0063DD10.descriptors[index].a,
                          D_0063DD10.descriptors[index].b, D_006AA900, flag);
            D_0063DD10.first[i].object = object;
            D_0063DD10.first[i].references = 1;
            return object;
        }
    }
    return 0;
}
