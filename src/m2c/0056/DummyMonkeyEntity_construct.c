#include "common.h"
#include "m2c_macros.h"
M2C_UNK Entity_construct_base();
void Puppet_construct();
void Puppet_addShapes();
u32 Puppet_setShadowMark();
void *monkeyProfile_find(const void *);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void Matrix_construct();
void boss_HitHistory_construct();
extern M2C_UNK DummyMonkeyEntity_vtable;
extern M2C_UNK DummyMonkeyTrigger_vtable;
extern M2C_UNK DummyMonkeyPart_vtable;
extern Name D_00706D00;
extern Name D_00706D20;
extern M2C_UNK D_00706D40;
extern M2C_UNK D_00706D50;
extern M2C_UNK D_00706D68;

void DummyMonkeyEntity_construct(void *self, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    float zero = 0.0f;
    /* matching device: align the local storage to a quadword. */
    u8 sp[0x80] __attribute__((aligned(16)));
    void *child;

    Entity_construct_base(self, &D_00706D40, 0x530, arg1, 3);
    M2C_FIELD(self, M2C_UNK **, 0) = &DummyMonkeyEntity_vtable;
    child = self + 0x110;
    M2C_FIELD(self, M2C_UNK **, 0x60) = &DummyMonkeyPart_vtable;
    M2C_FIELD(self, void **, 0x64) = monkeyProfile_find((const void *)arg1);
    M2C_FIELD(self, _Bool *, 0x68) = 0;
    Matrix_construct(self + 0x70);
    M2C_FIELD(self, s32 *, 0xCC) = 9;
    M2C_FIELD(self, s128 *, 0xE0) = (s128) M2C_FIELD((void *)arg4, s128 *, 0);
    M2C_FIELD(self, s32 *, 0xC8) = 9;
    M2C_FIELD(self, f32 *, 0xD0) = zero;
    M2C_FIELD(self, M2C_UNK **, 0xC0) = &DummyMonkeyTrigger_vtable;
    M2C_FIELD(self, s128 *, 0xF0) = (s128) M2C_FIELD((void *)arg4, s128 *, 0x10);
    M2C_FIELD(self, _Bool *, 0xB0) = 0;
    M2C_FIELD(self, _Bool *, 0xC4) = 0;
    M2C_FIELD(self, s32 *, 0x100) = 0;
    *(Name *)(sp + 0x40) = Octaword_fromText((const char *)&D_00706D50);
    *(Name *)(sp + 0x60) = Octaword_fromText((const char *)&D_00706D68);
    /* matching device: finish constructing the names before setting up the call. */
    __asm__ volatile("");
    Puppet_construct(child, self, arg2, arg3, sp + 0x40, sp + 0x60);
    boss_HitHistory_construct(self + 0x290);
    M2C_FIELD(self, s128 *, 0x30) = arg2;
    M2C_FIELD(self, f32 *, 0x524) = 0.0f;
    M2C_FIELD(self, f32 *, 0x1C0) = 4.5f;
    M2C_FIELD(self, f32 *, 0x528) = 0.0f;
    M2C_FIELD(self, f32 *, 0x52C) = 0.0f;
    __builtin_memcpy(sp + 0x60, &D_00706D00, 32);
    M2C_FIELD(self, _Bool *, 0x520) = 0;
    Puppet_addShapes(child, sp + 0x60);
    *(Name *)(sp + 0x60) = D_00706D20;
    Puppet_setShadowMark(child, sp + 0x60);
    M2C_FIELD(self, _Bool *, 0x1BD) = 1;
}
