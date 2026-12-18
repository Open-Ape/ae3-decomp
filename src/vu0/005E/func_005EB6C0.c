#include "common.h"
#include "m2c_macros.h"

void func_0015DF6C(void *, void *);
s32 func_001651E4(void *);
void *func_001652A8(u16 *);
/* The tail call forwards the index and the output matrix to func_0050C9C0. */
s32 func_00256490(s32 *, s32, void *);
void func_00441F40(void *);
typedef struct { s128 x, y, z, w; } Matrix;
/* matching device: pass the position in a packed integer register for both transforms. */
Matrix *func_0047DAE4(void *, s128);

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the fourth basis vector in vf0. */
register v4sf basis asm("vf0");

static inline s128 TransformOrigin(const v4sf *m)
{
    v4sf acc = __builtin_mips5900_vmulbc(15, m[0], basis, 1, m[0]);
    acc = __builtin_mips5900_vmaddbc(15, acc, m[1], basis, 2, m[1]);
    acc = __builtin_mips5900_vmaddbc(15, acc, m[2], basis, 4, m[2]);
    /* matching device: keep the fourth column in vf1 through the multiply-add. */
    register v4sf w asm("vf1") = m[3];
    __asm__("" : "+j"(w));
    v4sf result = __builtin_mips5900_vmaddbc(15, acc, w, basis, 8, w);
    /* matching device: retain w until the result reaches a separate register. */
    __asm__("" : "+j"(result) : "j"(w));
    return (s128)result;
}

void func_005EB6C0(void *arg0) {
    u8 sp[0xC0] __attribute__((aligned(16)));
    s128 first;
    s128 second;
    void *secondHandle;
    void *firstHandle;
    Matrix *source1;
    Matrix *source2;

    if (M2C_FIELD(arg0, s32 *, 0xC20) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0xC0C) != 0) {
            firstHandle = arg0 + 0xC24;
            func_00441F40(sp);
            func_00256490(M2C_FIELD(arg0, s32 **, 0xB54), M2C_FIELD(arg0, s32 *, 0xC18), sp);
            first = TransformOrigin((const v4sf *)sp);
            func_00256490(M2C_FIELD(arg0, s32 **, 0xB54), M2C_FIELD(arg0, s32 *, 0xC1C), sp);
            second = TransformOrigin((const v4sf *)sp);
            if (func_001651E4(firstHandle) != 0) {
                func_00441F40((sp + 0x80));
                source1 = func_0047DAE4((sp + 0x80), first);
                *(Matrix *)(sp + 0x40) = *source1;
                func_0015DF6C(func_001652A8(firstHandle), (sp + 0x40));
            }
            secondHandle = arg0 + 0xC28;
            if (func_001651E4(secondHandle) != 0) {
                func_00441F40((sp + 0x40));
                source2 = func_0047DAE4((sp + 0x40), second);
                *(Matrix *)(sp + 0x80) = *source2;
                func_0015DF6C(func_001652A8(secondHandle), (sp + 0x80));
            }
        }
    }
}
