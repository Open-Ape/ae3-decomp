#include "common.h"

typedef struct {
    void **start;
    void **finish;
    void **end;
    s32 pad[3];
} ItemGroup005098B0;

typedef struct {
    ItemGroup005098B0 *start;
    ItemGroup005098B0 *finish;
    ItemGroup005098B0 *end;
} GroupVector005098B0;

/* Find item in a list of item lists; return the list and the index in it. */
s32 DrawList_findTexture(GroupVector005098B0 *groups, void *item, ItemGroup005098B0 **outGroup, s32 *outIndex) {
    u32 i = 0;
    u32 j;
    ItemGroup005098B0 *g;
outer:
    g = &groups->start[i];
    j = 0;
    if (i < (u32)(groups->finish - groups->start)) goto inner;
    /* matching device: keep the zero result on the exit path. */
    __asm__ volatile("");
    return 0;
inner:
    if (j < (u32)(g->finish - g->start)) goto cmp;
    i++;
    goto outer;
cmp:
    if (*(void **)((u8 *)g->start + (j << 2)) != item) goto next;
    *outIndex = j;
    *outGroup = &groups->start[i];
    return 1;
next:
    j++;
    goto inner;
}
