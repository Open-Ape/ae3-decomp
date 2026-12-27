#include "common.h"

typedef struct {
    u32 packed;
    u32 depth;
    u32 phase;
    u8 *table;
} Sg2Lfo;

typedef struct {
    u32 flags;      /* 0x00 */
    s32 state;      /* 0x04 */
    s32 pad08[6];
    s32 count;      /* 0x20 */
    s32 note;       /* 0x24 */
    s32 unk28;      /* 0x28 */
    s32 unk2C;      /* 0x2C */
    s32 unk30;      /* 0x30 */
    s32 unk34;      /* 0x34 */
    s32 pad38[6];
    s32 unk50;      /* 0x50 */
    s32 pad54[2];
    s32 unk5C;      /* 0x5C */
    s32 unk60;      /* 0x60 */
    s32 unk64;      /* 0x64 */
    s32 pad68[2];
    s32 unk70;      /* 0x70 */
    s32 unk74;      /* 0x74 */
    s32 unk78;      /* 0x78 */
    s32 pad7C;
    Sg2Lfo lfo;     /* 0x80 */
    s32 pad90[8];
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    f32 unkC0;
    f32 unkC4;
    f32 unkC8;
    f32 unkCC;
    f32 unkD0;
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
    f32 unkE0;
    f32 unkE4;
} Sg2Voice;

typedef struct {
    s32 pad0[2];
    s32 mask;
    s32 ids[48];
} Sg2VoiceTable;

s32 DIntr(void);
s32 EIntr(void);
Sg2Voice *Sg2SlotHandle_getSlot(s32 id);
s32 Sg2SlotHandle_toIndex(s32 id);
s32 Sg2Slot_isBadIndex(s32 ch);
s32 Sg2SlotHandle_isValid(s32 id);
s32 Sg2Iop_getVoiceEnvelope(s32 ch);
s32 Sg2Slot_free(s32 id);
s32 Sg2Slot_reset(s32 ch);
s32 Sg2Iop_queueCommand(s32 cmd, s32 ch, s32 a, s32 b);
s32 Sg2Slot_mixVolume(Sg2Voice *v, s32 *a, s32 *b);
extern Sg2VoiceTable D_0074E280;

s32 D_0072C648[2];
s32 D_0072C650[2];
s32 D_0072C658[2];
s32 D_0072C660[2];
s32 D_0072C668[2];
s32 D_0072C670[2];

void Sg2Slot_update(void) {
    s32 i;
    s32 old = DIntr();

    for (i = 0; i < 48; i++) {
        s32 id = D_0074E280.ids[i];
        Sg2Voice *v = Sg2SlotHandle_getSlot(id);
        s32 ch = Sg2SlotHandle_toIndex(id);
        s32 changed;
        s32 upd;
        s32 vel;
        s32 oct;
        s32 pan;
        s32 fine;

        if (Sg2Slot_isBadIndex(ch)) {
            continue;
        }
        if (!Sg2SlotHandle_isValid(id)) {
            continue;
        }
        if (v->flags & 2) {
            D_0072C650[ch < 24 ? 0 : 1] |= (ch < 24 ? 1 << ch : 1 << (ch - 24));
        }
        if (!(v->flags & 1)) {
            continue;
        }
        v->count++;
        if (v->state > 0 && v->count >= 3) {
            if (Sg2Iop_getVoiceEnvelope(ch) < 2) {
                Sg2Slot_free(id);
                Sg2Slot_reset(ch);
                continue;
            }
        }
        if (v->flags == 0) {
            continue;
        }

        changed = 0;
        if (v->flags & 0x20) {
            f32 step = v->unkB4;
            s32 a = (s32)v->unkB8;
            s32 b;
            v->unkB8 = v->unkB8 + step;
            b = (s32)v->unkB8;
            if (b != a) {
                v->unk50 += b;
                v->unkB8 = v->unkB8 - (f32)b;
                if ((step > 0.0f && v->unk50 >= (s32)v->unkB0) ||
                    (step < 0.0f && v->unk50 <= (s32)v->unkB0)) {
                    v->unkB4 = 0.0f;
                    v->unk50 = (s32)v->unkB0;
                    v->flags &= ~0x20;
                }
                changed = 1;
            }
        }
        if (v->flags & 0x40) {
            f32 step = v->unkC0;
            s32 a = (s32)v->unkC4;
            s32 b;
            v->unkC4 = v->unkC4 + step;
            b = (s32)v->unkC4;
            if (b != a) {
                v->unk5C += b;
                v->unkC4 = v->unkC4 - (f32)b;
                if ((step > 0.0f && (f32)v->unk5C >= v->unkBC) ||
                    (step < 0.0f && (f32)v->unk5C <= v->unkBC)) {
                    v->unkC0 = 0.0f;
                    v->unk5C = (s32)v->unkBC;
                    v->flags &= ~0x40;
                }
                changed = 1;
            }
        }
        if (v->flags & 0x100) {
            changed = 1;
            v->flags &= ~0x100;
        }
        if (v->flags & 0x1000) {
            changed = 1;
            v->flags &= ~0x1000;
        }
        if (v->flags & 0x2000) {
            changed = 1;
            v->flags &= ~0x2000;
        }
        if (changed) {
            s32 save = v->unk50;
            s32 out[2];
            Sg2Slot_mixVolume(v, &out[0], &out[1]);
            if (v->unk70 != out[0]) {
                v->unk70 = out[0];
            }
            if (v->unk74 != out[1]) {
                v->unk74 = out[1];
            }
            v->unk50 = save;
            if (!(v->flags & 0x8000)) {
                Sg2Iop_queueCommand(1, ch, v->unk70, v->unk74);
            } else {
                Sg2Iop_queueCommand(1, ch, 0, 0);
            }
        }

        upd = 0;
        vel = v->unk60;
        oct = 0;
        pan = v->unk64;
        fine = 0;
        if (!(v->flags & 0x4000)) {
            if (v->flags & 0x10) {
                v->unkD0 = v->unkD0 + v->unkCC;
                if ((v->unkCC > 0.0f && v->unkD0 >= v->unkC8) ||
                    (v->unkCC < 0.0f && v->unkD0 <= v->unkC8)) {
                    v->unkD0 = v->unkC8;
                    v->unkCC = 0.0f;
                    v->flags &= ~0x10;
                }
                {
                    s32 x = (s32)v->unkD0;
                    upd = 1;
                    oct = x / 12;
                    fine = (x % 12) * 4 / 3;
                }
            }
            if (v->flags & 0x200) {
                if (v->unkDC != v->unkD8) {
                    s32 x, q, r;
                    v->unkE4 = v->unkE4 + v->unkE0;
                    if (v->unkE4 > 480.0f) {
                        v->unkE4 = 480.0f;
                    }
                    if (v->unkE4 < -480.0f) {
                        v->unkE4 = -480.0f;
                    }
                    x = (s32)v->unkE4;
                    upd = 1;
                    q = x / 12;
                    r = (x % 12) * 4 / 3;
                    v->unkD8 = v->unkD4 + q;
                    oct += q;
                    if (v->unkDC != v->unkD8) {
                        fine += r;
                    }
                } else {
                    v->note = v->unkDC;
                    v->flags &= ~0x200;
                }
            }
            if (v->flags & 0x400) {
                Sg2Lfo *l = &v->lfo;
                if (v->lfo.packed & 0xF000) {
                    v->lfo.packed = (v->lfo.packed & 0xFFF) | ((u16)((v->lfo.packed >> 12) - 1) << 12);
                    l->phase += v->lfo.packed & 0xFFF;
                } else {
                    v->lfo.packed |= 0x6000;
                }
                if (l->phase >= 0xF0) {
                    l->phase = (l->packed & 0xFFF) >> 1;
                }
                upd = 1;
                pan = l->table[l->phase >> 2] * l->depth / 255 - ((l->depth + 1) >> 1) + 0x40;
            }
        }
        if (v->flags & 0x80) {
            upd = 1;
            v->flags &= ~0x80;
        }
        if (!upd) {
            continue;
        }
        if (v->state == 1) {
            if (pan >= 0x40) {
                s32 d = (pan - 0x40) * vel;
                oct += d / 64;
                fine += d / 4 - (d / 64) * 16;
            } else {
                s32 d = (0x40 - pan) * vel;
                fine += (d / 64) * 16 - d / 4;
                oct -= d / 64;
            }
            vel = 1;
            pan = 0x40;
        }
        oct += v->unk2C; oct += v->note;
        fine += v->unk30;
        {
            s32 a2 = v->unk28 << 24; s32 a3;
            a2 |= (oct << 16) & 0xFF0000; a2 |= (fine << 8) & 0xFF00; a2 |= pan;
            a3 = vel << 24;
            if (!(v->flags & 0x4000)) {
                a3 |= v->unk78 + v->unk34 - 0x1000;
            }
            Sg2Iop_queueCommand(4, ch, a2, a3);
        }
    }

    if (D_0072C670[0] != D_0072C668[0] || D_0072C670[1] != D_0072C668[1]) {
        Sg2Iop_queueCommand(9, 0, D_0072C668[0], D_0072C668[1]);
        D_0072C670[0] = D_0072C668[0];
        D_0072C670[1] = D_0072C668[1];
    }
    if (D_0072C660[0] != D_0072C658[0] || D_0072C660[1] != D_0072C658[1]) {
        Sg2Iop_queueCommand(10, 0, D_0072C658[0], D_0072C658[1]);
        D_0072C660[0] = D_0072C658[0];
        D_0072C660[1] = D_0072C658[1];
    }
    if (D_0072C648[0] + D_0072C648[1]) {
        Sg2Iop_queueCommand(7, 0, D_0072C648[0], D_0072C648[1]);
        D_0072C648[0] = 0;
        D_0072C648[1] = 0;
    }
    if (D_0072C650[0] + D_0072C650[1]) {
        Sg2Iop_queueCommand(8, 0, D_0072C650[0], D_0072C650[1]);
        D_0072C650[0] = 0;
        D_0072C650[1] = 0;
    }
    if (old) {
        EIntr();
    }
}
