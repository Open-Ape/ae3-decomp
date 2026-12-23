#include "common.h"

typedef struct Ent { s32 a, b, c, d; } Ent;
typedef struct Name { char s[0x20]; } Name;

typedef struct Node {
    Name name;      /* 0x00 */
    s32 w20;        /* 0x20 */
    s32 idx;        /* 0x24 */
    s32 w28;        /* 0x28 */
} Node;

typedef struct Mgr {
    Ent *ents;      /* 0x00 */
    s32 cap;        /* 0x04 */
    u16 *free;      /* 0x08 */
    s32 nfree;      /* 0x0C */
    u8 list[1];     /* 0x10 */
} Mgr;

Node *func_0036F1EC(void *);
void Octaword_fromText(void *, const char *);
s32 func_00521648(Mgr *, Name *);
s32 func_00522398(Mgr *, Ent *, Node *, s32);
s32 func_005222B4(Mgr *, Node *, s32);
s32 func_0036F274(void *, Node *);



s32 func_00521D50(Mgr *self, const char *name, s32 arg, u8 flag)
{
    Name tmp;
    Ent ent;
    Node *node;
    s32 ret;

    node = func_0036F1EC(self->list);
    Octaword_fromText(node, name);
    node->w28 = arg;
    node->idx = -1;
    node->w20 = 0;
    Octaword_fromText(&tmp, name);
    ret = func_00521648(self, &tmp);
    if (ret < 0) {
        Ent *pe = &ent;
        s32 i;
        func_00522398(self, pe, node, arg);
        if (self->nfree < self->cap) {
            i = self->free[self->nfree++];
        } else {
            i = -1;
        }
        ret = i;
        *(Ent *)((u8 *)self->ents + (i << 4)) = *pe;
        node->idx = ret;
    }
    if (func_005222B4(self, node, flag) == 0) {
        func_0036F274(self->list, node);
    }
    return ret;
}
