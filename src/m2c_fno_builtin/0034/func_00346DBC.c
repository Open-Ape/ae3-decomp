/* matching device: -Os -G0 -fno-builtin preserves the EE instruction selection and scheduling. */
#include "common.h"
#include "m2c_macros.h"
f64 fptodp(f32);
M2C_UNK func_0015C07C();
M2C_UNK func_0015C098();
M2C_UNK func_0015C0B4();
s32 func_0015C1E8();
M2C_UNK func_0015DB9C();
M2C_UNK func_0015DC24();
M2C_UNK func_0015DC68();
f32 func_003478B4(f32, f32);
M2C_UNK sprintf();
M2C_UNK strcpy();
extern M2C_UNK D_00697231;
extern M2C_UNK D_00697233;
extern M2C_UNK D_00697234;
extern M2C_UNK D_00697235;
extern void *D_00697238;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A5B48;
extern M2C_UNK D_006A5B78;
extern M2C_UNK D_006A5C10;
extern M2C_UNK D_006A5C28;
extern M2C_UNK D_006B3900;
extern M2C_UNK D_007116C0;
extern M2C_UNK D_007116E8;
extern M2C_UNK D_00711700;
extern M2C_UNK D_00711710;
extern M2C_UNK D_00711720;
extern M2C_UNK D_00711738;
extern M2C_UNK D_00711750;
extern M2C_UNK D_00711758;

void func_00346DBC(void) {
    u8 sp[0xD0];
    s32 temp_a0;

    typedef long long v2di __attribute__((vector_size(16)));
    s128 v = M2C_FIELD(M2C_FIELD(M2C_FIELD(D_00697238, void **, 0), void **, 0x40), s128 *, 0xE0), upper;
    union { s32 bits; f32 value; } lo, hi;
    /* matching device: take the low word of each 64-bit lane. */
    __asm__("sll %0,%1,0" : "=r"(lo.bits) : "r"(v));
    upper = (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0);
    /* matching device: extract the upper pair with word sign extension. */
    __asm__("sll %0,%1,0" : "=r"(hi.bits) : "r"(upper));
    sprintf(sp, &D_007116C0, fptodp(func_003478B4(hi.value, lo.value) * 57.295776f));
    func_0015DB9C(&M2C_FIELD(sp, M2C_UNK *, 0xC0));
    M2C_FIELD(sp, M2C_UNK **, 0x34) = &D_007116E8;
    M2C_FIELD(sp, M2C_UNK **, 0x30) = &D_006A5B78;
    func_0015DC68(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x30));
    M2C_FIELD(sp, M2C_UNK **, 0x30) = &D_006A3638;
    M2C_FIELD(sp, M2C_UNK **, 0x40) = &D_006A5B48;
    M2C_FIELD(sp, M2C_UNK **, 0x44) = &D_00711700;
    M2C_FIELD(sp, M2C_UNK **, 0x48) = &D_00697231;
    func_0015DC68(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x40));
    M2C_FIELD(sp, M2C_UNK **, 0x40) = &D_006A3638;
    M2C_FIELD(sp, M2C_UNK **, 0x50) = &D_006A5B48;
    M2C_FIELD(sp, M2C_UNK **, 0x54) = &D_00711710;
    M2C_FIELD(sp, M2C_UNK **, 0x58) = &D_00697235;
    func_0015DC68(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x50));
    M2C_FIELD(sp, M2C_UNK **, 0x50) = &D_006A3638;
    M2C_FIELD(sp, M2C_UNK **, 0x60) = &D_006A5B48;
    M2C_FIELD(sp, M2C_UNK **, 0x64) = &D_00711720;
    M2C_FIELD(sp, M2C_UNK **, 0x68) = &D_00697233;
    func_0015DC68(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x60));
    M2C_FIELD(sp, M2C_UNK **, 0x70) = &D_006A5B48;
    M2C_FIELD(sp, M2C_UNK **, 0x60) = &D_006A3638;
    M2C_FIELD(sp, M2C_UNK **, 0x74) = &D_00711738;
    M2C_FIELD(sp, M2C_UNK **, 0x78) = &D_00697234;
    func_0015DC68(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x70));
    M2C_FIELD(sp, M2C_UNK **, 0x70) = &D_006A3638;
    M2C_FIELD(sp, M2C_UNK **, 0x84) = &D_00711750;
    M2C_FIELD(sp, M2C_UNK **, 0x80) = &D_006A5C28;
    strcpy(&M2C_FIELD(sp, M2C_UNK *, 0x88), sp);
    func_0015DC68(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x80));
    M2C_FIELD(sp, M2C_UNK **, 0x80) = &D_006A3638;
    func_0015C098(func_0015C1E8(), 0x10, 0x1E, 0xB4, 0xF0, sp + 0xC0);
    temp_a0 = func_0015C1E8();
    M2C_FIELD(sp, M2C_UNK **, 0xB0) = &D_006B3900;
    func_0015C07C(temp_a0, &M2C_FIELD(sp, M2C_UNK **, 0xB0));
    M2C_FIELD(sp, M2C_UNK **, 0xB0) = &D_006A5C10;
    func_0015C0B4(func_0015C1E8(), &D_00711758);
    M2C_FIELD(D_00697238, s32 *, 4) = 0;
    M2C_FIELD(D_00697238, s8 *, 8) = 1;
    func_0015DC24(&M2C_FIELD(sp, M2C_UNK *, 0xC0));
}
