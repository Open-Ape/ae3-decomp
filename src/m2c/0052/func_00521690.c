#include "common.h"

typedef struct Ent { void *a; f32 b; f32 c; s32 d; } Ent;
typedef struct Name { char s[0x20]; } Name;

typedef struct Node {
    Name name;          /* 0x00 */
    struct Node *next;  /* 0x20 */
    s32 idx;            /* 0x24 */
    s32 w28;            /* 0x28 */
} Node;

typedef struct Mgr {
    Ent *ents;      /* 0x00 */
    s32 cap;        /* 0x04 */
    u16 *free;      /* 0x08 */
    s32 nfree;      /* 0x0C */
    u8 list[0x10];  /* 0x10 */
    u8 hash[1];     /* 0x20 */
} Mgr;

extern u8 D_006EE7E8[];

void Octaword_fromText(void *, const char *);
Node *func_0036D6F4(void *, Name *);
s32 func_0036D7C8(void *, Node *);
s32 func_0036D610(void *, Node *, Node *);
s32 func_00522398(Mgr *, Ent *, Node *, s32);
s32 func_0036F274(void *, Node *);

static inline void FreeNode(Mgr *self, Node *node)
{
    s32 idx;
    Ent *e;

    func_0036D7C8(self->hash, node);
    idx = node->idx;
    e = (Ent *)((u8 *)self->ents + (idx << 4));
    e->a = D_006EE7E8;
    e->b = 0;
    e->c = 0;
    e->d = 0;
    self->free[--self->nfree] = idx;
}

static inline void Unlink(Mgr *self, Node *prev, s32 arg)
{
    Node *n;

    for (n = prev->next; n != 0; n = n->next) {
        if (n->w28 == arg) {
            prev->next = n->next;
            func_0036F274(self->list, n);
            return;
        }
        prev = n;
    }
}

void func_00521690(Mgr *self, const char *name, s32 arg)
{
    Name tmp;
    Node *node;
    Node *n;
    Node *next;

    Octaword_fromText(&tmp, name);
    n = node = func_0036D6F4(self->hash, &tmp);
    if (node == 0) {
        return;
    }
    if (arg == 0) {
        FreeNode(self, node);
        while (n != 0) {
            next = n->next;
            func_0036F274(self->list, n);
            n = next;
        }
        return;
    }
    if (node->w28 == arg) {
        Node *nx = node->next;
        if (nx != 0) {
            Ent *e = (Ent *)((u8 *)self->ents + (node->idx << 4));
            func_00522398(self, e, nx, nx->w28);
            nx->idx = node->idx;
            func_0036D7C8(self->hash, node);
            func_0036D610(self->hash, nx, nx);
            func_0036F274(self->list, node);
        } else {
            FreeNode(self, node);
            func_0036F274(self->list, node);
        }
    } else {
        Unlink(self, node, arg);
    }
}
