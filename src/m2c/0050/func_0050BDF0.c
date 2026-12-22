#include "common.h"

/* func_0050BDF0: release the node with the given id from an id-indexed pool (twin of func_0050ED94).
   func_0050BE80, right after it, copies out the 32-byte data of every live node. */

typedef struct Data {
    u128 a;
    u128 b;
} Data;

typedef struct Node {
    s32 id;
    s32 pad[3];
    Data data;
} Node;

typedef struct Pool {
    Node **table;
    s32 *free;
    s32 count;
    s32 cap;
} Pool;

typedef struct Obj {
    s32 unk0;
    s32 sub[4];
    Pool pool;
} Obj;

s32 func_0036D7C8(Obj *o, Data *p);
s32 func_0036F274(void *a, Node *n);

s32 func_0050BDF0(Obj *o, s32 idx)
{
    Pool *p = &o->pool;
    Node *n = p->table[idx];
    s32 id;

    if (n != 0) {
        id = n->id;
        o->pool.count--;
        p->table[id] = 0;
        p->free[p->count] = id;
        func_0036D7C8(o, &n->data);
        func_0036F274(&o->sub, n);
        return 1;
    }
    return 0;
}

static inline u8 pool_valid(Obj *o, s32 i)
{
    if (i < 0 || i >= o->pool.cap) return 0;
    return o->pool.table[i] != 0;
}

s32 func_0050BE80(Obj *o, Data *out, s32 max)
{
    s32 n = 0;
    s32 i;
    s32 cap = o->pool.cap;

    for (i = 0; i < cap && n < max; i++) {
        if (pool_valid(o, i)) {
            out++;
            out[-1] = o->pool.table[i]->data;
            n++;
        }
    }
    return n;
}
