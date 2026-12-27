#include "common.h"
#include "m2c_macros.h"

void music_keepLoud(void);
void transmitters_add(s32, void *, void *);
f32 distanceScale_atPosition(s128);
s32 Puppet_isDrawn(void *, u8, u8);
void Puppet_preDraw(void *);
void monkeyModel_addShadow(void *);
void MonkeyGadget_followHand(s32);
void MonkeyTransmitter_update(void *, void *);

void monkeyBody_preDraw(void *arg0) {
    s32 temp_t7;
    void *temp_s0;

    M2C_FIELD(arg0, s8 *, 0x51) = 0;
    Puppet_preDraw(M2C_FIELD(arg0, void **, 0x14));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), _Bool *, 0x80) = 0;
    if (Puppet_isDrawn(M2C_FIELD(arg0, void **, 0x14), 1, 0) != 0) {
        monkeyModel_addShadow(M2C_FIELD(arg0, void **, 0x14));
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), u8 *, 0xD4) == 0) {
        temp_s0 = M2C_FIELD(arg0, void **, 0x14);
        M2C_FIELD(temp_s0, f32 *, 0x9C) = distanceScale_atPosition(M2C_FIELD(temp_s0, s128 *, 0x40));
    }
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_t7 != 0) {
        MonkeyGadget_followHand(temp_t7);
    }
    if (M2C_FIELD(arg0, s32 *, 0x38) == 2) {
        music_keepLoud();
    }
    MonkeyTransmitter_update(M2C_FIELD(arg0, u8 **, 0) + 0x80, M2C_FIELD(arg0, void **, 0x14));
    u8 *second = M2C_FIELD(arg0, u8 **, 0);
    u8 *first = M2C_FIELD(arg0, u8 **, 4);
    transmitters_add(1, first + 0x10, second + 0x80);
}
