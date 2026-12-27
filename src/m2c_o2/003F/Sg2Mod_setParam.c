// Sg2 (-O2): sound-object parameter setter (Sg2Mod_setParam) and getter (Sg2Mod_getParam). Sg2Mod_setParam(id, cmd, val,
// val2): with interrupts disabled, looks up the sound object of id and applies one parameter (cmd is one bit flag:
// 0x1/0x10000 set the 0x2C/0x30 pair, 0x100 derives 0x1C-0x28 from it, 0x1000 sets a mask, 0x2000/
// 0x4000/0x8000 per-channel values, ...) to the object and to every active voice it owns (Sg2Slot_listOfOwner/FE108).
#include "common.h"

typedef struct Ch {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 pad0C[0x18 - 0x0C];
    s32 unk18;
    u8 pad1C[0x38 - 0x1C];
    s16 unk38;
    s16 unk3A;
    u8 pad3C[0x70 - 0x3C];
} Ch;

typedef struct Snd {
    u8 pad00[0x4];
    s32 unk4;
    u8 pad08[0x14 - 0x08];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 pad4C[0x2C0 - 0x4C];
    Ch ch[16];
} Snd;

s32 DIntr(void);
s32 EIntr(void);
s32 sh_isValid(s32 id);
Snd *sh_getPointer(s32 id);
s32 Sg2Slot_listOfOwner(s32 *out, s32 owner);
s32 Sg2Slot_listOfOwnerChannel(s32 *out, s32 owner, s32 ch);
s32 Sg2Slot_setPlayerVolume(s32 h, s32 a, s32 b);
s32 Sg2Slot_setBankVolume(s32 h, s32 a);
s32 Sg2Slot_setPlayerPan(s32 h, s32 a);
s32 Sg2Slot_setPlayerPitch(s32 h, s32 a);
s32 Sg2Slot_setVolumePhase(s32 h, s32 a, s32 b);
s32 Sg2Slot_setVelocity(s32 h, s32 a);
s32 Sg2Slot_setTonePan(s32 h, s32 a);
s32 Sg2Mod_setVoicesMuted(s32 id, s32 a);
s32 Sg2Mod_setVoicesFrozen(s32 id, s32 a);
s32 Sg2Mod_cutVoices(s32 id);
s32 Sg2Mod_releaseVoices(s32 id);
s32 Sg2SlotHandle_toIndex(s32 h);
s32 Sg2Slot_enableReverb(s32 a, s32 b);

/* Changes one property of a player, such as volume, pan, pause, fade, pitch or reverb, and of all voices it plays. */
s32 Sg2Mod_setParam(s32 id, s32 cmd, s32 val, s32 val2)
{
    s32 list[48];
    s32 mask[2];
    s32 intr;
    s32 i;
    s32 j;
    Snd *p;

    intr = DIntr();
    if (sh_isValid(id)) {
        p = sh_getPointer(id);
        switch (cmd) {
        case 0x1:
            p->unk2C = val;
            p->unk30 = val;
            p->unk3C = val;
            for (i = Sg2Slot_listOfOwner(list, p->unk4) - 1; i >= 0; i--) {
                Sg2Slot_setPlayerVolume(list[i], val, val);
            }
            break;
        case 0x2:
            if (p->unk14 == 2) {
                for (i = Sg2Slot_listOfOwner(list, p->unk4) - 1; i >= 0; i--) {
                    Sg2Slot_setBankVolume(list[i], val);
                }
            }
            break;
        case 0x4:
            p->unk40 = val;
            for (i = Sg2Slot_listOfOwner(list, p->unk4) - 1; i >= 0; i--) {
                Sg2Slot_setPlayerPan(list[i], val);
            }
            break;
        case 0x8:
            if (p->unk14 == 1) {
                p->unk44 = val - 0x40;
            }
            break;
        case 0x10:
            p->unk38 = val;
            Sg2Mod_setVoicesMuted(id, val);
            break;
        case 0x20:
            p->unk38 = val;
            if (val) {
                Sg2Mod_cutVoices(id);
            }
            break;
        case 0x40:
            p->unk38 = val;
            if (val) {
                Sg2Mod_releaseVoices(id);
            }
            break;
        case 0x80:
            Sg2Mod_setVoicesFrozen(id, val);
            break;
        case 0x100:
            if (val2) {
                s32 a = val2;
                s32 b = val2;
                s32 c = p->unk2C;
                s32 d = p->unk30;
                if (d < c) {
                    b *= d;
                    b /= c;
                    p->unk20 = val * d / c;
                    p->unk1C = val;
                    if (val < c) {
                        a = -a;
                        b = -b;
                    }
                } else if (c < d) {
                    a *= c;
                    a /= d;
                    p->unk1C = val * c / d;
                    p->unk20 = val;
                    if (val < d) {
                        a = -a;
                        b = -b;
                    }
                } else {
                    p->unk1C = val;
                    p->unk20 = val;
                    if (val < c) {
                        a = -a;
                        b = -b;
                    }
                }
                p->unk34 = 1;
                p->unk28 = b;
                p->unk24 = a;
            }
            break;
        case 0x200:
            p->unk48 = val;
            for (i = Sg2Slot_listOfOwner(list, p->unk4) - 1; i >= 0; i--) {
                Sg2Slot_setPlayerPitch(list[i], val);
            }
            break;
        case 0x400:
            if (val * val == 1 && val2 * val2 == 1) {
                for (j = 0; j < 16; j++) {
                    p->ch[j].unk38 = val;
                    (p->ch + j)->unk3A = val2;
                }
                for (i = Sg2Slot_listOfOwner(list, p->unk4) - 1; i >= 0; i--) {
                    Sg2Slot_setVolumePhase(list[i], val, val2);
                }
            }
            break;
        case 0x800:
            p->unk18 = val;
            break;
        case 0x1000:
            if (val > 0) {
                mask[1] = 0;
                mask[0] = 0;
                val = 0x7F;
                for (i = Sg2Slot_listOfOwner(list, p->unk4) - 1; i >= 0; i--) {
                    mask[Sg2SlotHandle_toIndex(list[i]) >= 24] |= (Sg2SlotHandle_toIndex(list[i]) < 24)
                        ? 1 << Sg2SlotHandle_toIndex(list[i])
                        : 1 << (Sg2SlotHandle_toIndex(list[i]) - 24);
                }
                if (mask[0]) {
                    Sg2Slot_enableReverb(0, mask[0]);
                }
                if (mask[1]) {
                    Sg2Slot_enableReverb(1, mask[1]);
                }
            } else {
                val = 0;
            }
            {
                for (j = 0; j < 16; j++) {
                    p->ch[j].unk18 = val;
                }
            }
            break;
        case 0x2000:
            p->ch[val].unk8 = val2;
            for (i = Sg2Slot_listOfOwnerChannel(list, p->unk4, val) - 1; i >= 0; i--) {
                Sg2Slot_setVelocity(list[i], val2);
            }
            break;
        case 0x4000:
            p->ch[val].unk0 = val2;
            for (i = Sg2Slot_listOfOwnerChannel(list, p->unk4, val) - 1; i >= 0; i--) {
                Sg2Slot_setTonePan(list[i], val2);
            }
            break;
        case 0x10000:
            p->unk2C = val;
            p->unk30 = val2;
            for (i = Sg2Slot_listOfOwner(list, p->unk4) - 1; i >= 0; i--) {
                Sg2Slot_setPlayerVolume(list[i], val, val2);
            }
            break;
        case 0x8000:
            p->ch[val].unk4 = val2;
            i = Sg2Slot_listOfOwnerChannel(list, p->unk4, val) - 1;
            if (val2) {
                for (; i >= 0; i--) {
                    Sg2Slot_setVelocity(list[i], 0);
                }
            } else {
                s32 x = p->ch[val].unk8;
                for (; i >= 0; i--) {
                    Sg2Slot_setVelocity(list[i], x);
                }
            }
            break;
        }
    }
    if (intr) {
        EIntr();
    }
    return 0;
}

/* Reads volume, pan or transposition of a player; nothing in the game calls it. */
s32 Sg2Mod_getParam(s32 id, s32 cmd, s32 *out1, s32 *out2)
{
    if (sh_isValid(id)) {
        Snd *p = sh_getPointer(id);
        switch (cmd) {
        case 0x1:
            *out1 = p->unk2C;
            *out2 = p->unk30;
            break;
        case 0x4:
            *out1 = p->unk40;
            break;
        case 0x8:
            *out1 = p->unk44;
            break;
        }
    }
    return 0;
}
