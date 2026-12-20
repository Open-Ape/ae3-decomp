#include "common.h"

/* Three parallel arrays inferred from the indexed stores at 0x0c, 0x18 and 0x24. */
typedef struct {
    s32 count;
    s32 ids[3];
    s32 vals[3];
    s32 keys[3];
} Links220C00;

typedef struct {
    s32 unk0;
    void *list;
    Links220C00 links;
    u8 pad30[8];
} Group220C00;

typedef struct {
    u8 pad0[0xC];
    s32 count;
    Group220C00 *groups;
} Self220C00;

s32 func_0021B3F8(void *list);
void *func_0021B404(void *list, s32 index);
s32 func_0021B444(void *list, s32 index);
s32 func_00220D14(Self220C00 *self, void *item);

void func_00220C00(Self220C00 *input)
{
    /* matching device: -fforce-addr and saved registers s1 and s5 keep the group lookup in the outer loop. */
    register Self220C00 *self asm("s1") = input;
    register s32 i asm("s5");
    s32 j;

    for (i = 0; i < self->count; i++) {
        /* matching device: load the array base in t7 before computing the list address. */
        register Group220C00 *base asm("t7") = self->groups;
        void *list = base[i].list;

        for (j = 0; j < func_0021B3F8(list); j++) {
            s32 id = func_00220D14(self, func_0021B404(list, j));

            if (id != -1) {
                self->groups[i].links.ids[self->groups[i].links.count] = id;
                self->groups[i].links.vals[self->groups[i].links.count] = func_0021B444(list, j);
                /* matching device: add the saved byte offset before the reloaded base. */
                Group220C00 *g = (Group220C00 *)((u32)i * sizeof(Group220C00) + (u32)self->groups);
                s32 n = g->links.count;
                g->links.count = n + 1;
                g->links.keys[n] = j;
            }
        }
    }
}
