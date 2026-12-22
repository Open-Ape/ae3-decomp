#include "common.h"

/* The symbol slot_on_se (0x003F8598, config/symbol_addrs.txt) is a ring-buffer write; the function whose assert
   message names "slot_on_se" ("sg2mod.c", line 0x426) is the next one, func_003F8690. Both are here. */

typedef struct {
    u8 buf[0x200];
    s32 pos;
} Sg2Ring;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    s8 b3;
    u16 h4;
    u16 h6;
    u16 h8;
    u8 pad_a;
    u8 bB;
    u8 bC;
    u8 bD;
    u8 bE;
    u8 bF;
} Sg2SeEntry;

typedef struct {
    u8 pad0;
    u8 b1;
    u8 pad2[2];
    u8 b4;
    u8 b5;
    u8 b6;
} Sg2SeHead;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[4];
    s32 f14;
    u8 pad18[4];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[8];
    s32 f30;
    s32 f34;
    u8 pad38[8];
    s32 f40;
    s16 h44;
    s16 h46;
    s32 f48;
    u8 pad4C[0x10];
    u16 h5C;
    u16 h5E;
    u16 h60;
    u16 h62;
    u8 pad64[4];
    Sg2SeHead *f68;
    Sg2SeEntry *f6C;
} Sg2Slot;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[8];
    s32 f18;
    u8 pad1C[0x10];
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[4];
    s32 f40;
    s32 f44;
    s32 f48;
    u8 pad4C[0xC];
    s32 f58;
    s32 f5C;
    u16 *f60;
    u8 pad64[0x250];
    Sg2Slot slots[1];
} Sg2Mod;

s32 func_00403808(s32 arg0);
void *func_00403410(s32 arg0);
s32 DIntr(void);
s32 func_0043FBF0(void);
void *memcpy(void *dst, const void *src, u32 n);

void slot_on_se(s32 arg0, s32 size, u8 *src) {
    if (func_00403808(arg0)) {
        Sg2Ring *ring = (Sg2Ring *)((u8 *)func_00403410(arg0) + 0x68);
        s32 old = DIntr();
        s32 room = 0x200 - ring->pos;
        s32 over = room - size;
        if (over >= 0) {
            memcpy(ring->buf + ring->pos, src, size);
            ring->pos = (ring->pos + size) & 0x1FF;
        } else {
            memcpy(ring->buf + ring->pos, src, room);
            memcpy(ring->buf, src + room, -over);
            ring->pos = -over;
        }
        if (old) {
            func_0043FBF0();
        }
    }
}

s32 D_0072C61C;

s32 func_004037C0(s32 arg0);
s32 func_003FF7F8(s32 arg0, s32 arg1);
s32 func_00400B58(s32 arg0);
s32 func_00400890(s32 arg0);
s32 func_00403BA8(const char *file, s32 line, const char *func, const char *msg);
s32 func_003FE360(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 func_003FE500(s32 arg0, s32 arg1);
s32 func_003FED10(s32 arg0);
s32 func_003FEDA0(s32 arg0, s32 arg1);
s32 func_003FE998(s32 arg0, s32 arg1);
s32 func_003FE9E8(s32 arg0, s32 arg1);
s32 func_003FEDF8(s32 arg0, s32 arg1);
s32 func_003FEEA8(s32 arg0, s32 arg1);
s32 func_003FFB60(s32 arg0, s32 arg1);
s32 func_003FFBD0(s32 arg0, s32 arg1);
s32 func_003FBCE8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_003FED58(s32 arg0);
s32 func_003FFA78(s32 arg0, s32 arg1);
s32 func_003FFAE8(s32 arg0, s32 arg1);
s32 func_003FEC18(s32 arg0, s32 arg1, s32 arg2);
s32 func_003FEBC0(s32 arg0, s32 arg1);
s32 func_003FEA40(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 func_003FE850(s32 arg0, s32 arg1);
s32 func_003FE8C8(s32 arg0, s32 arg1);
s32 func_003FE940(s32 arg0, s32 arg1);
s32 func_003FECA8(s32 arg0, s32 arg1, s32 arg2);
s32 func_003FE5D0(s32 arg0, s32 arg1, s32 arg2);
u64 func_00422D30(u64, u64);
s32 func_003FE6D0(s32 arg0, s32 arg1);
s32 func_00402E18(s32 arg0);
s32 func_003FE658(s32 arg0, s32 arg1);
s32 func_003F9BF0(Sg2Slot *arg0);
s32 func_003FE7F8(s32 arg0, s32 arg1);
s32 func_003FE748(s32 arg0, s32 arg1);
s32 func_003FE7A0(s32 arg0, s32 arg1);
s32 func_003FE480(s32 arg0, s32 arg1);
s32 func_003FF948(s32 arg0, s32 arg1);

#define VCORE(v) ((v) < 24 ? 0 : 1)
#define VBIT(v) ((v) < 24 ? 1 << (v) : 1 << ((v) - 24))

static inline s32 clamp_vol(s32 v) {
    if (v >= 0x80) {
        v = 0x7F;
    }
    if (v <= 0) {
        v = 1;
    }
    return v;
}

void func_003F8690(s32 arg0) {
    Sg2Mod *mod;
    Sg2Slot *slot;
    Sg2SeHead *head;
    Sg2SeEntry *ent;
    s32 prog;
    s32 vc;
    s32 voice;
    s32 adsr1;
    s32 adsr2;

    func_004037C0(D_0072C61C);
    mod = func_00403410(D_0072C61C);
    if (mod->f38 == 1) {
        return;
    }
    slot = &mod->slots[arg0];
    head = slot->f68;
    if (head == NULL) {
        return;
    }
    ent = slot->f6C;
    if (ent == NULL) {
        return;
    }
    {
        s32 n = slot->f1C;
        s32 b = head->b6;
        if (b - n > 0) {
            return;
        }
        ent += n - b;
    }
    slot->f6C = ent;
    prog = ent->b0;
    if (prog != 0) {
        func_003FF7F8(mod->f0, prog);
    }
    vc = func_00400B58(mod->f18);
    voice = func_00400890(vc);
    if (voice == -1) {
        func_00403BA8("sg2mod.c", 0x426, "slot_on_se", "warning! There were no left slots in Sg2SlotFreeSearch()\n");
        return;
    }
    func_003FE360(2, vc, mod->f4, mod->f0, slot->f40, ent->b1);
    func_003FE500(vc, prog);
    if (ent->bF & 1) {
        func_003FED10(vc);
    }
    {
        s32 idx = !(ent->bF & 0x40) ? ent->bE : head->b5;
        if (mod->f58 > 0) {
            func_003FEDA0(vc, mod->f5C + mod->f60[idx]);
        }
    }
    func_003FE998(vc, (ent->bF & 0x10) ? head->b4 : ent->bD);
    func_003FE9E8(vc, slot->f34);
    if (ent->bF & 0x20) {
        func_003FEDF8(vc, 10);
        func_003FEEA8(vc, 0x7F);
    }
    if (ent->bF & 2) {
        func_003FFB60(VCORE(voice), VBIT(voice));
        func_003FBCE8(5, 0, voice, ent->b2);
    } else {
        func_003FFBD0(VCORE(voice), VBIT(voice));
    }
    if (slot->f30) {
        func_003FED58(vc);
    }
    if (slot->f24 == 0x7F) {
        func_003FFA78(VCORE(voice), VBIT(voice));
    } else if (ent->bF & 0x80) {
        func_003FFA78(VCORE(voice), VBIT(voice));
    } else {
        func_003FFAE8(VCORE(voice), VBIT(voice));
    }
    adsr1 = ent->h6;
    if (slot->h5C) {
        adsr1 = (adsr1 & 0x80FF) | slot->h5C;
    }
    if (slot->h5E) {
        adsr1 = (adsr1 & 0xFF0F) | slot->h5E;
    }
    adsr2 = ent->h8;
    if (slot->h60) {
        adsr2 = (adsr2 & 0x803F) | slot->h60;
    }
    if (slot->h62) {
        adsr2 = (adsr2 & 0xFFE0) | slot->h62;
    }
    func_003FEC18(vc, adsr1, adsr2);
    func_003FEBC0(vc, mod->f48);
    func_003FEA40(vc, slot->f1C, mod->f44, ent->b2, ent->b3, slot->f48);
    func_003FE850(vc, mod->f40);
    func_003FE8C8(vc, clamp_vol(slot->fC));
    func_003FE940(vc, clamp_vol(ent->bC));
    func_003FECA8(vc, slot->h44, slot->h46);
    func_003FE5D0(vc, mod->f2C, mod->f30);
    {
        s64 t = slot->f14;
        t = t * slot->f20;
        t = t * slot->f68->b1;
        t = t * ent->bB;
        func_003FE6D0(vc, (s32)func_00422D30(t, 0x1F417F));
    }
    func_003FE658(vc, func_00402E18(mod->f0));
    func_003FE7F8(vc, func_003F9BF0(slot));
    func_003FE748(vc, slot->f14);
    func_003FE7A0(vc, slot->f20);
    func_003FE480(vc, (ent->h4 << mod->f8) + mod->fC);
    func_003FF948(VCORE(voice), VBIT(voice));
}
