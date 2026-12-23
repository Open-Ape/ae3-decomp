#include "common.h"

typedef struct Item Item;
typedef struct {
    void *unk0;
    void (*fn4)(Item *);
    void (*fn8)(Item *);
    void (*fnC)(Item *);
    void (*fn10)(Item *);
} ItemVtbl;
struct Item {
    ItemVtbl *vt;
};

typedef struct {
    Item **start;
    Item **end;
    s32 unk8;
    s32 count;
    s32 off;
    s32 cur;
    u8 pad18[0x30 - 0x18];
    u8 unk30;
    u8 unk31;
} Inner;

typedef struct {
    s32 hold[16];
    u8 unk40;
    u8 unk41;
    u8 pad42[0x48 - 0x42];
    Inner *in;
} Obj;

typedef struct {
    u8 pad[0x10];
} PadPort;

extern PadPort D_00699D38[];

void func_0015C584(Obj *o);
s32 func_0015C5E8(Obj *o, s32 i);
s32 func_0015C5FC(Obj *o, s32 i);
s32 func_0015C60C(Obj *o, s32 i);
s32 func_0015C710(Obj *o, s32 i, s32 a, s32 b);
s32 func_0015CE0C(Obj *o);
s32 func_0015CEE0(Obj *o);
s32 func_0015DB20(u8 *p);
s32 func_0038AA78(PadPort *p, s32 a);
s32 func_0015D728(Obj *o);

void func_0015CFC4(Obj *o) {
    s32 i;
    s32 n;
    Item *item;

    if (o->in == NULL) {
        return;
    }
    func_0015C584(o);
    if (func_0015C60C(o, 6) && o->in->unk30 == 0) {
        if (func_0015DB20(&o->in->unk31)) {
            if (o->unk40 == 0) {
                o->unk41 = 0;
                o->unk40 = 1;
            } else if (o->unk41 == 0) {
                o->unk41 = 1;
            } else {
                o->unk41 = 0;
                o->unk40 = 0;
            }
        } else {
            o->unk41 ^= 1;
        }
    }
    if (o->unk40 == 1 || o->unk41 == 1) {
        return;
    }
    if (func_0015C710(o, 2, 20, 3)) {
        func_0015CE0C(o);
    } else if (func_0015C710(o, 3, 20, 3)) {
        func_0015CEE0(o);
    }
    if (!func_0015C5E8(o, 13) || !func_0015C5E8(o, 14)) {
        if (func_0015C710(o, 14, 20, 3)) {
            for (i = 0; i < o->in->count / 2; i++) {
                if (func_0015CEE0(o)) {
                    break;
                }
            }
        } else if (func_0015C710(o, 13, 20, 3)) {
            for (i = 0; i < o->in->count / 2; i++) {
                if (func_0015CE0C(o)) {
                    break;
                }
            }
        }
    }
    n = 1;
    item = *(Item **)((u8 *)o->in->start + ((o->in->cur + o->in->off) << 2));
    if (func_0015C5E8(o, 10)) {
        n = 10;
    }
    if (func_0015C5E8(o, 11)) {
        n *= 100;
    }
    if (func_0015C5FC(o, 4) > 60 || func_0015C5FC(o, 5) > 60) {
        n *= 5;
    }
    if (func_0015C710(o, 4, 20, 2)) {
        s32 j; /* own counter per loop: keeps live range splitting off it, as retail */
        for (j = 0; j < n; j++) {
            item->vt->fn8(item);
        }
    }
    if (func_0015C710(o, 5, 20, 2)) {
        s32 j; /* own counter per loop: keeps live range splitting off it, as retail */
        for (j = 0; j < n; j++) {
            item->vt->fnC(item);
        }
    }

    if (func_0038AA78(&D_00699D38[0], 0) == 5 || func_0038AA78(&D_00699D38[1], 0) == 5) {
        if (o->in != NULL && o->in->unk30 == 0) {
            item->vt->fn4(item);
        }
    }
    if (o->in != NULL) {
        Item *it = *(Item **)((u8 *)o->in->start + ((o->in->cur + o->in->off) << 2));

        it->vt->fn10(it);
    }
    if (o->in != NULL) {
        o->in->unk30 = 0;
    }
    if (func_0015C60C(o, 8)) {
        func_0015D728(o);
        /* matching device: keeps the last call from becoming a tail jump. */
        __asm__("");
    }
}

void func_0015D3A0(void) {
}
