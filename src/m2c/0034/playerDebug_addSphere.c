#include "common.h"

typedef struct {
    void *table;
    int id;
    u128 v;
    f32 x;
} Message;
extern u8 PlayerDebugSphere_vtable[];
extern void *playerDebug;
void playerDebug_add(void *, Message *, int);

void playerDebug_addSphere(int id, u128 v, f32 x, u8 flag)
{
    Message m;
    m.table = PlayerDebugSphere_vtable;
    m.id = id;
    m.v = v;
    m.x = x;
    playerDebug_add(playerDebug, &m, flag);
}
