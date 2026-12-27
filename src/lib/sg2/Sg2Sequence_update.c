#include "common.h"

typedef struct {
    s32 state;
    s32 unk4;
    s32 unk8;
    u8 padC[0x24 - 0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[8];
    double unk38;
    double unk40;
    double unk48;
    double unk50;
    double unk58;
    u8 *unk60;
    u8 pad64[4];
    u8 unk68;
    u8 pad69[0x78 - 0x69];
    double unk78;
} Sg2Slot;

typedef void (*Sg2Cmd)(Sg2Slot *);

extern Sg2Slot D_0074E440[8];
extern u8 D_0074E840[];
extern u8 D_0074F040[];
extern double D_0072C570;
extern Sg2Cmd Sg2Sequence_EventHandlers[];
s8 D_0072C688;
s32 D_0072C694;
s32 D_0072C698;
s32 D_0072C69C;

s32 DIntr(void);
s32 EIntr(void);
s32 Sg2Mod_queueBytes(s32, s32, void *);

void Sg2Sequence_update(void) {
    s32 i;
    s32 old;
    Sg2Slot *s;
    s32 v[2];

    i = 0;
    old = DIntr();
    s = D_0074E440;
    do {
        D_0072C694 = 0;
        D_0072C698 = 0;
        D_0072C688 = i;
        if (s->state == 2) {
            double t = s->unk48;
            double n;
            v[0] = (s32)((double)(s32)t * (1.0 / s->unk38));
            n = t + s->unk40;
            s->unk48 = n;
            s->unk58 = s->unk58 + s->unk78 * D_0072C570;
            v[1] = (s32)((double)(s32)n * (1.0 / s->unk38));
            if (v[0] != v[1]) {
                if (v[1] != v[0]) {
                    s->unk28++;
                    if (s->unk24 < s->unk28) {
                        s->unk28 = 1;
                        s->unk2C++;
                    }
                }
            }
            while (s->unk48 - s->unk50 >= 0.0) {
                u64 d;
                u64 c;
                if (s->unk60 == 0) {
                    break;
                }
                if ((s8)*s->unk60 < 0) {
                    s->unk68 = *s->unk60;
                    s->unk60++;
                }
                Sg2Sequence_EventHandlers[(s->unk68 & 0xF0) >> 4](s);
                if (s->unk60 == 0) {
                    break;
                }
                d = 0;
                do {
                    c = *s->unk60++;
                    d = (d << 7) + (c & 0x7F);
                } while (c & 0x80);
                s->unk50 = s->unk50 + d;
            }
            if (D_0072C694) {
                Sg2Mod_queueBytes(s->unk8, D_0072C694, D_0074E840);
            }
        }
        i++;
        s++;
    } while (i < 8);
    if (D_0072C69C) {
        s32 j;
        for (j = 0; j < D_0072C69C; j += D_0074F040[j + 1] + 2) {
            Sg2Mod_queueBytes(D_0074F040[j], D_0074F040[j + 1], &D_0074F040[j + 2]);
        }
        D_0072C69C = 0;
    }
    if (old) {
        EIntr();
    }
}
