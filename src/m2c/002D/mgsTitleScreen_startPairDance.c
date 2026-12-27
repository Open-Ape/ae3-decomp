#include "common.h"
#include "m2c_macros.h"

void Puppet_show(void *, s32);
void Puppet_applyMotions(void *);
s32 Puppet_setMotion(void *, const void *, s32, s32, f32);
void Puppet_setRate(void *, u32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);

/* The paired calls use adjacent model pointers and names 32 bytes apart. */
void mgsTitleScreen_startPairDance(void *self, const void *data)
{
    void *first = M2C_FIELD(self, void **, 0xF0);
    void *second;
    void **p;
    /* matching device: reuse the saved data register for the loop counter. */
    register s32 i asm("s2");

    M2C_FIELD(self, s128 *, 0xC0) = M2C_FIELD(data, const s128 *, 0x40);
    M2C_FIELD(self, s128 *, 0xA0) = M2C_FIELD(data, const s128 *, 0x60);
    M2C_FIELD(self, s128 *, 0xB0) = M2C_FIELD(data, const s128 *, 0x70);
    M2C_FIELD(self, s128 *, 0x80) = M2C_FIELD(data, const s128 *, 0x80);
    M2C_FIELD(self, s128 *, 0x90) = M2C_FIELD(data, const s128 *, 0x90);
    if (Puppet_setMotion(first, data, 1, 0, 0.0f))
        Puppet_applyMotions(first);
    Puppet_getMotionLength(first, 0, 0);
    Puppet_setRate(M2C_FIELD(self, void **, 0xF0), 0, 0.33f);

    second = M2C_FIELD(self, void **, 0xF4);
    if (Puppet_setMotion(second, data + 0x20, 1, 0, 0.0f))
        Puppet_applyMotions(second);
    p = self + 0xF8;
    Puppet_getMotionLength(second, 0, 0);
    Puppet_setRate(M2C_FIELD(self, void **, 0xF4), 0, 0.33f);
    i = 4;
    do {
        Puppet_show(*p, 0);
        p++;
        i--;
    } while (i >= 0);
}
