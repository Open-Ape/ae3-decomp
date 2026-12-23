/* matching device: -mno-check-zero-division omits the trap and -fforce-addr preserves the address calculation. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));

static inline s32 equal128(u128 a, u128 b)
{
    Words cmp = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    /* matching device: reduce the equality mask to one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(cmp));
    return result;
}

/* Each name has two separately compared quadwords. */
struct Name {
    s128 a, b;
    int nonempty() const
    {
        int empty = 0;
        if (equal128(a, 0))
            empty = equal128(b, 0) != 0;
        int result;
        /* matching device: invert the zero flag before the branch. */
        __asm__("xori %0,%1,1" : "=r"(result) : "r"(empty));
        return result;
    }
};
typedef float Vec __attribute__((vector_size(16)));
extern "C" Vec func_00359D08();
extern "C" Name Octaword_fromText(const char *);
extern "C" void func_00165578(u16 *, Name *, Vec);
extern "C" s32 func_001651E4(u16 *);
extern "C" void *func_001652A8(u16 *);

extern "C" void func_005C65E4(void *self)
{
    /* The empty name occupies the first 32 bytes of the frame. */
    Name zero;
    if (M2C_FIELD(self, s32 *, 0x3F0) % 5 == 0) {
        Name *key = (Name *)((u8 *)self + 0x2E0);
        zero.a = 0;
        /* matching device: keep the second store after the first compare. */
        *(volatile s128 *)&zero.b = 0;
        if (key->nonempty()) {
            Name copy = Octaword_fromText((const char *)key);
            u16 handle[2];
            Vec pos = M2C_FIELD(self, Vec *, 0x360);
            Vec offset = func_00359D08();
            offset = __builtin_mips5900_vmulf(15, offset, 1.0f, offset);
            offset = __builtin_mips5900_vadd(15, pos, offset, offset);
            func_00165578(handle, &copy, offset);
            if (func_001651E4(handle))
                M2C_FIELD(func_001652A8(handle), s128 *, 0x40) = M2C_FIELD(self, s128 *, 0xB0);
        }
    }
}
