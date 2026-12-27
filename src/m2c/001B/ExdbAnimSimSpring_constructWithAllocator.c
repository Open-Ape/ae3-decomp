#include "common.h"

typedef struct Vt Vt;
typedef struct Res { Vt *vt; } Res;
struct Vt { s32 (*alloc)(Res *, s32, void *); };

typedef struct Node {
    struct Node **owner;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Res *res;
} Node;

extern s32 exdb_open(void *, void *);
extern void *operator_new(s32);
extern s32 NameMap_construct(void *);
extern s32 exdb_getRowCount(void);
extern s32 ExdbAnimSimSpring_readRows(Node *, void *);
extern s32 ExdbAnimSimSpring_addRowNames(Node *);
extern s32 exdb_close(void *);
extern u8 D_006D6BE0[];

static inline s32 vcall(Res *r, s32 n, void *p) { return r->vt->alloc(r, n, p); }

/* Builds the table of swinging model parts from a file in memory, using the given allocator; called when the settings
 * tables of the game are loaded, for animsimSpring.exdb and animsimWing.exdb. */
void ExdbAnimSimSpring_constructWithAllocator(Node **out, void *ctx, void *arg, Res *res) {
    Node *n;
    Node *m;
    *out = 0;
    if (ctx == 0) return;
    exdb_open(ctx, arg);
    n = operator_new(0x18);
    NameMap_construct(&n->unk10);
    n->res = res;
    n->owner = out;
    *out = n;
    n->unk8 = exdb_getRowCount();
    m = *out;
    m->unk4 = vcall(m->res, m->unk8 << 6, D_006D6BE0);
    ExdbAnimSimSpring_readRows(*out, ctx);
    ExdbAnimSimSpring_addRowNames(*out);
    exdb_close(ctx);
}
