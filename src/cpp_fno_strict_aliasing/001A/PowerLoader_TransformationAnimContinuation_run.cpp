/* matching device: -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"

struct Arr_001A1910 {
    s32 *data;
    s32 count;
};
struct Info_001A1910 {
    u8 pad0[0x38];
    s32 *data;
    s32 count;
};
struct Obj_001A1910 {
    u8 pad0[0x30];
    void *unk30;
    u8 pad1[0x84 - 0x34];
    s32 unk84;
    s32 unk88;
    Info_001A1910 *unk8C;
    u8 pad2[0x6E8 - 0x90];
    s32 unk6E8;
    u8 pad3[0x6FD - 0x6EC];
    u8 unk6FD;
    u8 pad4[0x800 - 0x6FE];
    u8 unk800[0x88];
    u8 unk888[1];
};

struct Name_001A1910 {
    char s[32];
} __attribute__((aligned(16)));

extern "C" s32 Puppet_replaceTexture(void *, Name_001A1910 *, Name_001A1910 *);
extern "C" void Pulse_start(void *);
extern "C" void ClutAnimation_setClip(void *, s32);
extern "C" s32 zak_pow_Machine_dispatch(Obj_001A1910 *, s32);

/* Activates the rider appearance and animation set, clears the reaction guard and requests Encounter after
 * transformation. */
extern "C" void PowerLoader_TransformationAnimContinuation_run(s32 a0, s32 a1, Obj_001A1910 *self)
{
    Name_001A1910 name1 = { "zak_pow_nrm_pipo_or" };
    Name_001A1910 name2 = { "zak_pow_nrm_pipo_o" };
    self->unk6FD = 0;
    Puppet_replaceTexture(self->unk30, &name2, &name1);
    self->unk6E8 = 1;
    self->unk88 = self->unk84;
    Pulse_start(self->unk800);
    s32 v = self->unk8C->count > 0 ? self->unk8C->data[0] : 0;
    ClutAnimation_setClip(self->unk888, v);
    zak_pow_Machine_dispatch(self, 5);
}
