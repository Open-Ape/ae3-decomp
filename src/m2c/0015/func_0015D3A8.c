#include "common.h"

typedef struct Node {
    u8 pad0[0x18];
    void *unk18;
    void *unk1C;
    void *unk20;
    void *unk24;
    void *unk28;
    struct Node *unk2C;
} Node;

typedef struct S {
    u8 pad0[0x40];
    u8 unk40;
    u8 unk41;
    u8 pad42[2];
    void *unk44;
    Node *unk48;
    Node *unk4C;
    void *unk50;
} S;

void *_Znwj(u32 n);
void func_0049BCDC(Node *n, s32 v);
void func_0015D7EC(S *s);

s32 func_0015D3A8(S *s, void *a, void *b, void *c, void *d, s32 e) {
    Node *n;
    s32 ok = 0;
    if (s->unk4C == 0) {
    n = _Znwj(0x54);
    func_0049BCDC(n, e);
    s->unk48 = n;
    s->unk4C = n;
    s->unk44 = 0;
    n->unk2C = 0;
    s->unk50 = 0;
    n->unk1C = b;
    n->unk20 = c;
    n->unk24 = d;
    n->unk18 = a;
    s->unk48->unk28 = 0;
    s->unk40 = 0;
    s->unk41 = 0;
    func_0015D7EC(s);
    ok = 1;
    }
    return ok;
}
