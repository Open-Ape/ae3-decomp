/* matching device: -fno-gcse keeps the handle computations on separate paths. */
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

/* The four consecutive quadword copies suggest a matrix. */
typedef struct { s128 row[4]; } Matrix;
void func_0015DF6C(void *, void *);
s32 func_001651E4(void *);
void func_00165220(u16 *);
void *func_001652A8(u16 *);
void func_00441F40(void *);
Matrix *func_0047DAE4(Matrix *, s128);

void func_005EC4A0(u8 *self)
{
    Matrix matrices[2];
    u16 *handle = (u16 *)(self + 0xBF2);
    /* matching device: keep a distinct handle on the inactive path. */
    __asm__("" : "+r"(handle));
    if (self[0xC0C]) {
        if (self[0xBF0]) {
            /* matching device: keep the bits of 7.0f in s1 across matrix initialization. */
            register s32 seven asm("s1") = 0x40E00000;
            s128 position = M2C_FIELD(self, s128 *, 0x30);
            func_00441F40(&matrices[1]);
            /* matching device: bind the preceding register choice here. */
            __asm__("" : "+r"(seven));
            u16 *active = (u16 *)(self + 0xBF2);
            matrices[0] = *func_0047DAE4(&matrices[1], position);
            func_0015DF6C(func_001652A8(active), matrices);
            /* matching device: pack the scalar bit patterns into four lanes. */
            M2C_FIELD(func_001652A8(active), s128 *, 0x40) =
                m2c_ee_ppacw_bits(m2c_ee_ppacw_bits(0x3F800000, seven),
                                  m2c_ee_ppacw_bits(seven, seven));
        }
    } else if (func_001651E4(handle)) {
        func_00165220(handle);
    }
}
