#include "common.h"
#include "game/enemies/GroundBehavior.h"

typedef struct Info_001788E0 {
    u8 pad0[0x20];
    f32 unk20;
    u8 pad1[0x28 - 0x24];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    u8 pad2[0x3C - 0x38];
    f32 unk3C;
    u8 pad3[0x48 - 0x40];
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
} Info_001788E0;

typedef struct Data_001788E0 {
    u8 pad0[0xC];
    Info_001788E0 *unkC;
    u8 pad1[0xAC - 0x10];
    f32 damage; /* of the last hit */
} Data_001788E0;

/* At the start of a hit reaction, scales three profile values according to the damage from the last hit. */
void GroundBehavior_getScaledDamageParameters(GroundBehavior *self, f32 *a, f32 *b, f32 *c)
{
    Data_001788E0 *d = self->actor;
    f32 s = 1.0f;
    Info_001788E0 *p = d->unkC;
    f32 v;

    *a = p->unk20;
    *b = p->unk3C;
    *c = p->unk48;
    v = d->damage;
    if (v <= p->unk4C) {
        s = p->unk28;
    } else if (v <= p->unk50) {
        s = p->unk2C;
    } else if (v <= p->unk54) {
        s = p->unk30;
    } else if (v <= p->unk58) {
        s = p->unk34;
    }
    *a *= s;
    *b *= s;
    *c *= s;
}
