/* matching device: -fno-schedule-insns keeps the zero pair live through the two scalar stores. */
#include "m2c_ee_packed.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { u128 a, b; };

extern "C" {
extern char D_006BA660[];
extern char D_006A3D48[];
extern void *D_006302D0;
Name Octaword_fromText(const char *s) throw();
void func_0020B498(void *self, const Name &n) throw();
}

/* Layout inferred from four aligned vector stores followed by two scalar stores. */
struct Obj_00452AB8 {
    void *vt;
    u8 pad4[0x9C];
    v4si vA0;
    v4si vB0;
    v4si vC0;
    v4si vD0;
    f32 fE0;
    f32 fE4;
};

extern "C" void func_00452AB8(Obj_00452AB8 *self)
{
    func_0020B498(self, Octaword_fromText(D_006BA660));

    /* matching device: share the scalar zero in t4 and its packed pair in t6. */
    register f32 zero asm("t4") = 0.0f;
    register v4si zz asm("t6") = (v4si)m2c_ee_ppacw_bits(zero, zero);
    v4si z = (v4si)__builtin_mips5900_ppacw(zz, zz);
    self->fE4 = zero;
    /* matching device: keep the bits of 10.0f in t5 for both lane pairs. */
    register s32 ten asm("t5") = 0x41200000;

    self->vD0 = z;
    /* matching device: the second pack selects only the low word of each scalar. */
    v4si xy = (v4si)m2c_ee_ppacw_bits(ten, zero);
    v4si zw = (v4si)m2c_ee_ppacw_bits(zero, ten);
    self->vC0 = z;
    self->vB0 = (v4si)__builtin_mips5900_ppacw(zw, xy);
    self->vA0 = (v4si)__builtin_mips5900_ppacw(zz, xy);
    self->fE0 = zero;
    self->vt = D_006A3D48;
    D_006302D0 = self;
}
