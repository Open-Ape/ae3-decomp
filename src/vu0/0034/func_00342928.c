#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

/* matching device: use VU0 for the vector addition and subtraction. */
typedef float Float4 __attribute__((vector_size(16)));

/* matching device: pack low lanes as two word pairs. */
#define pair(a, b) ({ s128 r; asm("ppacw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })

void *func_0020BA94(void);
void *func_002689F8(char *);
s32 func_0028598C(void **);
void func_00285CF4(void *, s32, void *);
void func_00285D2C(void *, s32, void *);
void func_0031C3A8(void *);
void *func_0032176C(void);
void func_00323C60(void *);
void func_00332444(void *);
void func_0033A404(s32 *, void *);
void func_0033C3E0(void *);
void func_003426A8(void *);
void func_00342B88(void *);
void func_00342E94(void *);
s32 func_00343800(void *);
void func_00347FE4(void *);
void func_00355BF0(void *, s128);
void func_00441F40(void *);
extern void *D_00697CF8;

/* The translation occupies the last row of the local matrix. */
void func_00342928(void *self)
{
    Float4 matrix[4];
    void *model;
    /* matching device: reuse s0 for the node and the final loop index. */
    register void *node asm("s0");
    void *group;
    /* matching device: keep the scalar zero and packed zero pair across calls. */
    register s32 scalarZero asm("s2");
    register s128 zeroPair asm("s3");

    func_003426A8(self);
    if ((M2C_FIELD(self, u8 *, 0x477) != 0) || (node = func_0020BA94(), (node == func_0032176C()))) {
        /* matching device: keep the bits of 0.1f in t6 for the second lane. */
        register s32 height asm("t6") = 0x3DCCCCCD;
        __asm__("" : "+r"(height));
        scalarZero = 0;
        /* matching device: materialize the scalar zero in s2. */
        __asm__("" : "+r"(scalarZero));
        /* matching device: load the owner in t5 before packing the vector. */
        register void *owner asm("t5") = M2C_FIELD(self, void **, 0x2E4);

        node = M2C_FIELD(owner, s32 **, 4);
        /* matching device: finish the node load before forming the offset. */
        __asm__ volatile("" : : : "memory");
        void *arg = self + 0x10;
        /* matching device: retain the upper pair in t7 until the argument is complete. */
        register s128 zero asm("t7") = pair(scalarZero, scalarZero);
        asm("" : "+r"(zero) : "r"(arg));
        /* matching device: build the argument directly in a1. */
        register s128 low asm("a1");
        asm volatile("ppacw %0,%1,%2" : "=r"(low) : "r"(height), "r"(scalarZero), "r"(arg));
        /* matching device: interleave the zero pair with the first two lanes. */
        asm volatile("ppacw %0,%1,%0" : "+r"(low) : "r"(zero));
        zeroPair = zero;
        func_00355BF0(arg, low);
        func_0033A404(node, self + 0x280);
        model = func_002689F8(*(char **)node);
        node = model;
        if (func_0028598C(model) > 0) {
            func_00441F40(matrix);
            func_00285D2C(node, 0, matrix);
            if (EQ128_ZERO((s128) M2C_FIELD(self, s128 *, 0x750)) != 0) {
                M2C_FIELD(self, s128 *, 0x750) = (s128)matrix[3];
            }
            s32 active = func_00343800(self);
            /* matching device: initialize t7 after the call on both paths. */
            register s128 offset asm("t7") = 0;
            if (active != 0) {
                offset = pair(zeroPair, pair(0x40C00000, scalarZero));
            }
            Float4 pos = M2C_FIELD(self, Float4 *, 0x750);
            Float4 base = M2C_FIELD(self, Float4 *, 0xD0);
            /* matching device: stage the base vector before subtracting it. */
            __asm__("" : "+j"(base));
            pos = __builtin_mips5900_vadd(15, pos, (Float4)offset, pos);
            matrix[3] = __builtin_mips5900_vsub(15, pos, base, pos);
            func_00285CF4(node, 0, matrix);
        }
        func_0033C3E0(M2C_FIELD(self, void **, 0x2E4));
        func_00342B88(self);
    }
    func_00342E94(self);
    group = M2C_FIELD(self, void **, 4);
    if (group != 0) {
        func_00323C60(group);
    }

    /* matching device: start the loop counter in s0 before the cleanup calls. */
    register u32 i asm("s0") = 0;
    func_0031C3A8(D_00697CF8);
    func_00332444(self + 0x2E8);
    func_00347FE4(self + 0x3D0);
    do {
        void *slot = self + i * 4;
        ++i;
        void *entry = M2C_FIELD(slot, void **, 0x404);
        if (entry)
            func_0033C3E0(entry);
    } while (i < 2);
}
