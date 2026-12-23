/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector addition. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;

void func_00108710(u128, const Name *);
void func_00109514(void *);
void func_0010E794(void *);
void func_00246604(void *);
void func_00276234(void *, s128 *);
void func_00276538(s32, s128);
Name Octaword_fromText(const char *);
extern const char D_006C3760[];

typedef float v4sf __attribute__((vector_size(16)));
static inline s128 addVector(s128 a, s128 b)
{
    v4sf x = (v4sf)a;
    return (s128)__builtin_mips5900_vadd(15, x, (v4sf)b, x);
}

void boss_Yellow_doPreDraw(void *self) {
    struct { s128 row[4]; Name name; } frame;
    s128 point;
    void *child;

    func_00276538(M2C_FIELD(self, s32 *, 0xE0), M2C_FIELD(self, s128 *, 0x100));
    func_00246604(self + 0x2690);
    child = M2C_FIELD(self, void **, 0x144);
    if (child != NULL) {
        M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *, void *), 0x2C)(frame.row, self);
        M2C_FIELD(child, s128 *, 0x180) = frame.row[0];
        M2C_FIELD(child, s128 *, 0x190) = frame.row[1];
        M2C_FIELD(child, s128 *, 0x1A0) = frame.row[2];
        M2C_FIELD(child, s128 *, 0x1B0) = frame.row[3];
        func_00276234(M2C_FIELD(self, void **, 0x144), self + 0xF0);
        func_0010E794(M2C_FIELD(self, void **, 0x144));
    }
    func_00109514(self + 0x2DB0);
    /* matching device: load the 18.0f bit pattern in t6 before the position. */
    register s32 height asm("t6") = 0x41900000;
    s128 pos = M2C_FIELD(self, s128 *, 0xF0);
    /* matching device: use t7 as the zero component of both pairs. */
    register s32 zero asm("t7") = 0;
    s128 hi = m2c_ee_ppacw_bits(zero, zero);
    s128 lo = m2c_ee_ppacw_bits(height, zero);
    s128 vec = m2c_ee_ppacw(hi, lo);
    point = addVector(pos, vec);
    frame.name = Octaword_fromText(D_006C3760);
    func_00108710(point, &frame.name);
}
