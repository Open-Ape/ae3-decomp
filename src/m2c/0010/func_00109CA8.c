#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
void func_0010BC58(void);
void func_00207F90(s32);
void func_0020AF68(void *);
void func_0038BF60(void *);
void func_0038C030(void *);
void func_0038C088(void *, s32, f32);
f32 func_0038C0DC(void *);
unsigned char func_0038C158(void *);
extern f32 D_00635488;

/* matching device: pin the max.s result in $f1 for the following store. */
static inline f32 EE_fmaxx(f32 a, f32 b)
{
    register f32 r asm("$f1");
    __asm__("max.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b));
    return r;
}

void func_00109CA8(void *arg0) {
    f32 temp_f1;
    void *temp_s0;

    if (M2C_FIELD(arg0, void **, 0x5C) != 0) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x60);

        if (!(temp_f1 == 0.0f)) {
            M2C_FIELD(arg0, f32 *, 0x60) = EE_fmaxx(0.0f, (f32) (temp_f1 - D_00635488));
        } else {
            if (M2C_FIELD(arg0, u8 *, 0x66) == 0) {
                if (M2C_FIELD(arg0, u8 *, 0x64) != 0) {
                    func_0010BC58();
                }
                func_0038C088(M2C_FIELD(arg0, void **, 0x5C), 0, 0.0f);
                func_00207F90((s32)arg0 + 0x58);
                M2C_FIELD(arg0, u8 *, 0x66) = 1U;
            }
            func_0038C0DC(M2C_FIELD(arg0, void **, 0x5C));
            if (func_0038C158(M2C_FIELD(arg0, void **, 0x5C)) != 0) {
                func_0038C030(M2C_FIELD(arg0, void **, 0x5C));
                temp_s0 = M2C_FIELD(arg0, void **, 0x5C);
                if (temp_s0 != 0) {
                    func_0038BF60(temp_s0);
                    _ZdlPv(temp_s0);
                }
                M2C_FIELD(arg0, void **, 0x5C) = 0;
                M2C_FIELD(arg0, s8 *, 0x65) = 0;
                func_0020AF68(arg0);
            }
        }
    }
}
