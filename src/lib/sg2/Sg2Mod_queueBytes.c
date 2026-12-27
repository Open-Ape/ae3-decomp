#include "common.h"

/* The symbol Sg2Mod_queueBytes (0x003F8598, config/symbol_addrs.txt) is a ring-buffer write; the function whose assert
   message names "slot_on_se" ("sg2mod.c", line 0x426) is the next one, slot_on_se. Both are here. */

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

s32 sh_isValid(s32 arg0);
void *sh_getPointer(s32 arg0);
s32 DIntr(void);
s32 EIntr(void);
void *memcpy(void *dst, const void *src, u32 n);

void Sg2Mod_queueBytes(s32 arg0, s32 size, u8 *src) {
    if (sh_isValid(arg0)) {
        Sg2Ring *ring = (Sg2Ring *)((u8 *)sh_getPointer(arg0) + 0x68);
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
            EIntr();
        }
    }
}

s32 D_0072C61C;

s32 sh_assertValid(s32 arg0);
s32 Sg2Slot_cutExclusiveGroup(s32 arg0, s32 arg1);
s32 Sg2Slot_allocate(s32 arg0);
s32 Sg2SlotHandle_toIndex(s32 arg0);
s32 sg2_debugPrint(const char *file, s32 line, const char *func, const char *msg);
s32 Sg2Slot_activate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 Sg2Slot_setExclusiveGroup(s32 arg0, s32 arg1);
s32 Sg2Slot_setFlag4(s32 arg0);
void Sg2Slot_setVibratoWave(s32 arg0, s32 arg1);
s32 Sg2Slot_setBendRange(s32 arg0, s32 arg1);
s32 Sg2Slot_setPitchBend(s32 arg0, s32 arg1);
s32 Sg2Slot_setVibratoSpeed(s32 arg0, s32 arg1);
s32 Sg2Slot_setVibratoDepth(s32 arg0, s32 arg1);
s32 Sg2Slot_addToCommandTenMask(s32 arg0, s32 arg1);
s32 Sg2Slot_removeFromCommandTenMask(s32 arg0, s32 arg1);
s32 Sg2Iop_queueCommand(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Sg2Slot_setHeld(s32 arg0);
s32 Sg2Slot_enableReverb(s32 arg0, s32 arg1);
s32 Sg2Slot_disableReverb(s32 arg0, s32 arg1);
s32 Sg2Slot_setEnvelope(s32 arg0, s32 arg1, s32 arg2);
s32 Sg2Slot_setPlayerPitch(s32 arg0, s32 arg1);
s32 Sg2Slot_setNote(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 Sg2Slot_setPlayerPan(s32 arg0, s32 arg1);
s32 Sg2Slot_setChannelPan(s32 arg0, s32 arg1);
s32 Sg2Slot_setTonePan(s32 arg0, s32 arg1);
s32 Sg2Slot_setVolumePhase(s32 arg0, s32 arg1, s32 arg2);
s32 Sg2Slot_setPlayerVolume(s32 arg0, s32 arg1, s32 arg2);
u64 __udivdi3(u64, u64);
s32 Sg2Slot_setNoteVolume(s32 arg0, s32 arg1);
s32 vab_getVolume(s32 arg0);
s32 Sg2Slot_setBankVolume(s32 arg0, s32 arg1);
s32 Sg2Mod_mapVelocity(Sg2Slot *arg0);
s32 Sg2Slot_setVelocity(s32 arg0, s32 arg1);
s32 Sg2Slot_setChannelVolume(s32 arg0, s32 arg1);
s32 Sg2Slot_setExpression(s32 arg0, s32 arg1);
s32 Sg2Slot_setSampleAddress(s32 arg0, s32 arg1);
s32 Sg2Slot_addKeyOn(s32 arg0, s32 arg1);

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

void slot_on_se(s32 arg0) {
    Sg2Mod *mod;
    Sg2Slot *slot;
    Sg2SeHead *head;
    Sg2SeEntry *ent;
    s32 prog;
    s32 vc;
    s32 voice;
    s32 adsr1;
    s32 adsr2;

    sh_assertValid(D_0072C61C);
    mod = sh_getPointer(D_0072C61C);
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
        Sg2Slot_cutExclusiveGroup(mod->f0, prog);
    }
    vc = Sg2Slot_allocate(mod->f18);
    voice = Sg2SlotHandle_toIndex(vc);
    if (voice == -1) {
        sg2_debugPrint("sg2mod.c", 0x426, "slot_on_se", "warning! There were no left slots in Sg2SlotFreeSearch()\n");
        return;
    }
    Sg2Slot_activate(2, vc, mod->f4, mod->f0, slot->f40, ent->b1);
    Sg2Slot_setExclusiveGroup(vc, prog);
    if (ent->bF & 1) {
        Sg2Slot_setFlag4(vc);
    }
    {
        s32 idx = !(ent->bF & 0x40) ? ent->bE : head->b5;
        if (mod->f58 > 0) {
            Sg2Slot_setVibratoWave(vc, mod->f5C + mod->f60[idx]);
        }
    }
    Sg2Slot_setBendRange(vc, (ent->bF & 0x10) ? head->b4 : ent->bD);
    Sg2Slot_setPitchBend(vc, slot->f34);
    if (ent->bF & 0x20) {
        Sg2Slot_setVibratoSpeed(vc, 10);
        Sg2Slot_setVibratoDepth(vc, 0x7F);
    }
    if (ent->bF & 2) {
        Sg2Slot_addToCommandTenMask(VCORE(voice), VBIT(voice));
        Sg2Iop_queueCommand(5, 0, voice, ent->b2);
    } else {
        Sg2Slot_removeFromCommandTenMask(VCORE(voice), VBIT(voice));
    }
    if (slot->f30) {
        Sg2Slot_setHeld(vc);
    }
    if (slot->f24 == 0x7F) {
        Sg2Slot_enableReverb(VCORE(voice), VBIT(voice));
    } else if (ent->bF & 0x80) {
        Sg2Slot_enableReverb(VCORE(voice), VBIT(voice));
    } else {
        Sg2Slot_disableReverb(VCORE(voice), VBIT(voice));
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
    Sg2Slot_setEnvelope(vc, adsr1, adsr2);
    Sg2Slot_setPlayerPitch(vc, mod->f48);
    Sg2Slot_setNote(vc, slot->f1C, mod->f44, ent->b2, ent->b3, slot->f48);
    Sg2Slot_setPlayerPan(vc, mod->f40);
    Sg2Slot_setChannelPan(vc, clamp_vol(slot->fC));
    Sg2Slot_setTonePan(vc, clamp_vol(ent->bC));
    Sg2Slot_setVolumePhase(vc, slot->h44, slot->h46);
    Sg2Slot_setPlayerVolume(vc, mod->f2C, mod->f30);
    {
        s64 t = slot->f14;
        t = t * slot->f20;
        t = t * slot->f68->b1;
        t = t * ent->bB;
        Sg2Slot_setNoteVolume(vc, (s32)__udivdi3(t, 0x1F417F));
    }
    Sg2Slot_setBankVolume(vc, vab_getVolume(mod->f0));
    Sg2Slot_setVelocity(vc, Sg2Mod_mapVelocity(slot));
    Sg2Slot_setChannelVolume(vc, slot->f14);
    Sg2Slot_setExpression(vc, slot->f20);
    Sg2Slot_setSampleAddress(vc, (ent->h4 << mod->f8) + mod->fC);
    Sg2Slot_addKeyOn(VCORE(voice), VBIT(voice));
}
