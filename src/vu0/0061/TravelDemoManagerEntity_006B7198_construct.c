/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: keep the VU constant vector in its hardware register. */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v) {
    v4sf t = __builtin_mips5900_vmul(15, v, v, v);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, t, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
}

/* Signatures inferred from the call sites and two 32-byte name copies. */
void _ZN8Animator19reservePostureArrayEi(s32, M2C_UNK);
void *_Znwj(u32);
M2C_UNK Entity_construct_base(void *, void *, s32, void *, s32);
s32 func_0023C194(s32, void *, s32);
void func_00275460(void *, void *, s128, s128, void *, void *);
s32 func_00276148(void *);
M2C_UNK Octaword_fromText(void *, void *);
extern M2C_UNK TravelDemoManagerEntity_006B7198_vtable;
extern M2C_UNK D_006B71D0;
extern M2C_UNK D_0071D150;
extern M2C_UNK D_0071D340;
typedef struct { s128 lo, hi; } Key;
extern Key D_0071DA00;
extern Key D_0071DA20;
extern M2C_UNK D_0071DA40;
extern M2C_UNK D_0071DA50;
extern M2C_UNK D_0071DA60;

void TravelDemoManagerEntity_006B7198_construct(void *self, void *owner) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *actor;
    void *storage;
    Key *key;
    s32 animator;

    Entity_construct_base(self, &D_0071D150, 0xB0, owner, 5);
    M2C_FIELD(self, void **, 0x64) = self;
    M2C_FIELD(self, _Bool *, 0x94) = 0;
    M2C_FIELD(self, M2C_UNK **, 0) = &TravelDemoManagerEntity_006B7198_vtable;
    M2C_FIELD(self, M2C_UNK **, 0x60) = &D_006B71D0;
    s128 pos = m2c_ee_vec4_bits(45.0f, 0, -82.0f, 1.0f);
    s128 raw = m2c_ee_vec4_bits(-1.0f, 0, 1.5f, 0);
    v4sf normal = normalized((v4sf)raw);
    s128 dir = (s128)normal;
    key = (Key *)(sp + 0x20);
    Octaword_fromText(sp, &D_0071D340);
    *(Key *)(self + 0x70) = *(Key *)sp;
    storage = _Znwj(0x180);
    *(Key *)sp = D_0071DA00;
    *key = D_0071DA20;
    func_00275460(storage, self, pos, dir, key, sp);
    M2C_FIELD(self, void **, 0x98) = storage;
    _ZN8Animator19reservePostureArrayEi(func_00276148(storage), 0xC8);
    actor = M2C_FIELD(self, void **, 0x98);
    M2C_FIELD(self, s32 *, 0x58) = 0;
    M2C_FIELD(actor, f32 *, 0x114) = 0.4f;
    /* matching device: pack the high pair in t6 so the flag can reuse t7. */
    s128 xy;
    register s128 zw asm("t6");
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(1.1f));
    xy = m2c_ee_ppacw_bits(1.1f, 1.1f);
    M2C_FIELD(actor, s128 *, 0x80) = m2c_ee_ppacw_bits(zw, xy);
    M2C_FIELD(self, f32 *, 0x5C) = 0.0f;
    M2C_FIELD(self, f32 *, 0x90) = 0.0f;
    M2C_FIELD(actor, _Bool *, 0xF0) = 1;
    animator = func_00276148(actor);
    Octaword_fromText(key, &D_0071DA40);
    M2C_FIELD(self, s32 *, 0x9C) = func_0023C194(animator, key, 0);
    Octaword_fromText(key, &D_0071DA50);
    M2C_FIELD(self, s32 *, 0xA0) = func_0023C194(animator, key, 0);
    Octaword_fromText(key, &D_0071DA60);
    M2C_FIELD(self, s32 *, 0xA4) = func_0023C194(animator, key, 0);
}
