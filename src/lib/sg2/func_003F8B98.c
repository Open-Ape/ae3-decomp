#include "common.h"

typedef struct {
    u8 buf[0x200];
    s32 w;
    s32 r;
    u8 msg[0x40];
    s32 len;
} Sg2MidiIn;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x10 - 0x8];
    s32 unk10;
    u8 pad14[0x1C - 0x14];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 pad38[0x68 - 0x38];
    Sg2MidiIn in;
} Sg2Seq;

typedef struct {
    void (*fn)(void);
    s32 n;
} Sg2MidiCmd;

extern Sg2MidiCmd D_0069E0A8[];
extern Sg2MidiCmd D_0069E120[];
extern u8 D_0072C480[];
s32 D_0072C614;
u8 *D_0072C618;
s32 D_0072C61C;

s32 DIntr(void);
s32 func_0043FBF0(void);
void func_00403118(void *);
s32 sh_next_class(void);
s32 func_00403808(s32);
s32 sh_iterator(void);
Sg2Seq *func_00403410(s32);
s32 func_003FDD38(s32);
s32 func_003F7F08(s32);

void func_003F8B98(void) {
    s32 old = DIntr();
    func_00403118(D_0072C480);
    while (func_00403808(sh_next_class())) {
        Sg2Seq *seq;
        Sg2MidiIn *in;
        s32 v = sh_iterator();
        D_0072C61C = v;
        D_0072C614 = v;
        seq = func_00403410(v);
        in = &seq->in;
        D_0072C618 = in->msg;
        while (in->w != in->r) {
            u8 c = in->buf[in->r];
            u32 idx; /* one variable for every path: retail keeps it in one register */
            in->r = (in->r + 1) & 0x1FF;
            if (c < 0xF7) {
                s32 len;
                if ((s8)c < 0) {
                    in->len = 0;
                }
                len = in->len;
                in->buf[len + 0x208] = c;
                in->len = ++len;
                if (in->buf[0x208] < 0xF0) {
                    Sg2MidiCmd *e;
                    idx = *D_0072C618 >> 4;
                    e = &D_0069E0A8[idx];
                    if (len >= e->n) {
                        e->fn();
                        in->len = 1;
                    }
                } else {
                    Sg2MidiCmd *e;
                    u32 st = *D_0072C618;
                    idx = st & 0xF;
                    e = &D_0069E120[idx];
                    if (len >= e->n) {
                        e->fn();
                        in->len = 1;
                    }
                }
            } else if (c == 0xF7) {
                u32 st = *D_0072C618;
                idx = st & 0xF;
                D_0069E120[idx].fn();
                in->len = 1;
            } else {
                Sg2MidiCmd *e;
                s32 len;
                if ((s8)c < 0) {
                    in->len = 0;
                }
                len = in->len;
                in->buf[len + 0x208] = c;
                in->len = ++len;
                idx = c & 0xF;
                e = &D_0069E120[idx];
                if (len >= e->n) {
                    e->fn();
                    in->len = 1;
                }
            }
        }
        if (seq->unk34) {
            s32 a = seq->unk2C + seq->unk24;
            seq->unk2C = a;
            seq->unk30 += seq->unk28;
            if ((seq->unk24 > 0 && a >= seq->unk1C) || (seq->unk24 < 0 && a <= seq->unk1C)) {
                seq->unk2C = seq->unk1C;
            }
            if ((seq->unk24 > 0 && seq->unk30 >= seq->unk20) || (seq->unk24 < 0 && seq->unk30 <= seq->unk20)) {
                seq->unk30 = seq->unk20;
            }
            if (seq->unk2C == seq->unk1C && seq->unk30 == seq->unk20) {
                seq->unk34 = 0;
            }
        }
        if (seq->unk10 && !func_003FDD38(seq->unk4)) {
            func_003F7F08(D_0072C61C);
            break;
        }
    }
    if (old) {
        func_0043FBF0();
    }
}
