#include "common.h"

typedef struct {
    u8 pad[0x14];
    void *owner;
    u8 skip[0x8D0 - 0x18];
    int active;
    void *slots[16];
} Group;

void func_002782D0(void *);
void func_0018270C(void *);

int func_00195BBC(Group *g)
{
    int i;
    func_002782D0(g->owner);
    for (i = 0; g->active && i < 16; ++i)
        if (g->slots[i])
            func_0018270C(g->slots[i]);
    return 0;
}
