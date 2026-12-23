#include "common.h"

typedef struct Name { char s[0x20]; } Name;
typedef struct Body { s64 d[0x25]; } Body;

typedef struct Node {
    Name name;      /* 0x00 */
    s32 w20;        /* 0x20 */
    s32 idx;        /* 0x24 */
    s32 w28;        /* 0x28 */
    s32 w2C;        /* 0x2C */
    Body body;      /* 0x30 */
    union Extra { s64 d[6]; s32 w[12]; } x158;     /* 0x158 */
} Node;

typedef struct Ent { Node *node; Body *body; void *x; s32 d; } Ent;

typedef struct Mgr {
    Ent *ents;      /* 0x00 */
    s32 cap;        /* 0x04 */
    u16 *free;      /* 0x08 */
    s32 nfree;      /* 0x0C */
    u8 list[0x10];  /* 0x10 */
    u8 tree[1];     /* 0x20 */
} Mgr;

Node *func_0036F1EC(void *);
void Octaword_fromText(void *, const char *);
s32 func_00521648(Mgr *, Name *);
s32 func_005222B4(Mgr *, Node *, s32);
s32 func_0036F274(void *, Node *);
u8 *func_0036D6F4(void *, Name *);

s32 func_00521994(Mgr *self, const char *name, const char *src, s32 arg)
{
    Name tmp;
    Ent ent;
    Node *node;
    s32 ret;
    s32 i;
    u8 *p;
    Body *b;
    Ent *pe;

    Octaword_fromText(&tmp, name);
    ret = func_00521648(self, &tmp);
    if (ret >= 0) {
        return ret;
    }
    node = func_0036F1EC(self->list);
    Octaword_fromText(node, name);
    node->w28 = arg;
    node->idx = -1;
    node->w20 = 0;
    Octaword_fromText(&tmp, src);
    p = func_0036D6F4(self->tree, &tmp);
    if (p == NULL) {
        func_0036F274(self->list, node);
        return -1;
    }
    b = &node->body;
    *b = *(Body *)(p + 0x30);
    ent.body = b;
    node->x158 = *(union Extra *)(p + 0x158);
    ent.x = &node->x158;
    ent.node = node;
    int count = self->nfree;
    int capacity = self->cap;
    node->x158.w[11] = arg;
    ent.d = 0;
    pe = &ent;
    if (count < capacity) {
        self->nfree = count + 1;
        i = self->free[count];
    } else {
        i = -1;
    }
    *(Ent *)((u8 *)self->ents + (s32)((u32)i << 4)) = *pe;
    node->idx = i;
    if (func_005222B4(self, node, 0) == 0) {
        func_0036F274(self->list, node);
    }
    return i;
}
