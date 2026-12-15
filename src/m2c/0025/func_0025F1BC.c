#include "common.h"

typedef struct { u8 pad0[0x34]; void *m34; } Inner_0025F1BC;
typedef struct { s32 m0; Inner_0025F1BC *p4; } Ent_0025F1BC;
typedef struct {
    u8 pad0[0x14];
    Ent_0025F1BC **arr;
    u8 pad18[0x24 - 0x18];
    u8 m24[0x34 - 0x24];
    void *m34;
} Obj_0025F1BC;

extern void func_0025EF28(void *a, void *b);
extern void func_0036F274(void *a, void *b);
extern void func_0050ED94(Obj_0025F1BC *o, s32 i);

void func_0025F1BC(Obj_0025F1BC **a0, s32 i) {
    Obj_0025F1BC *o = *a0;
    func_0025EF28(o->m34, o->arr[i]->p4->m34);
    func_0036F274(o->m24, o->arr[i]->p4);
    func_0050ED94(o, i);
}
