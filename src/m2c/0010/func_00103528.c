#include "common.h"

typedef struct Sub {
    s32 pad0[8];
    s32 key;
    s32 pad24;
    s32 a;
    s32 b;
} Sub;

typedef struct Ent {
    s32 pad0;
    u16 n;
    u16 flag;
    Sub *subs;
} Ent;

typedef struct Hdr {
    u8 pad[0x14];
    u16 count;
    u16 pad16;
    Ent *ents;
} Hdr;

typedef struct Obj {
    Hdr *hdr;
    u8 *mats;
    u16 *idx;
} Obj;

s32 func_003AFC08(void *);
s32 func_003B7A00(s32, void *);
s32 func_003B76D0(s32, s32);
u32 func_003B7740(s32, f32);
s32 func_003AFE58(s32, u64, u64);
s32 func_003BE100(void *, s32, void *);
s32 func_00103444(s32, s32, s32, s32, void *);
void func_003B7798(s32, s32);

void func_00103528(Obj *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 mtx[0x40];
    u8 buf[0x20];
    Hdr *hdr;
    s32 use;
    s32 count;
    s32 i;
    s32 j;
    s32 n;
    s32 r;

    use = 1;
    hdr = arg0->hdr;
    count = hdr->count;
    func_003AFC08(buf);
    func_003B76D0(arg1, func_003B7A00(arg1, buf));
    r = func_003AFE58(func_003B7740(arg1, 0.0f), 0x42, 0);
    if (arg0->idx == 0 || arg0->mats == 0) {
        use = 0;
    }
    for (i = 0; i < count; i++) {
        if (hdr->ents[i].flag == 0) {
            continue;
        }
        n = hdr->ents[i].n;
        if (use) {
            u16 k = arg0->idx[i];
            if (k == 0xFFFF) {
                continue;
            }
            func_003BE100(mtx, arg2, arg0->mats + k * 64);
        }
        for (j = 0; j < n; j++) {
            Sub *s = &hdr->ents[i].subs[j];
            if (s->key == arg3) {
                r = func_00103444(r, arg1, s->a, s->b, mtx);
            }
        }
    }
    func_003B7798(arg1, r);
}
