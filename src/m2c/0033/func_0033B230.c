#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
s32 func_0023CE90(void *);
void *func_0033A8E0(void *, void *);
M2C_UNK func_0033B374();
u8 func_00346D74(void);
void func_00441F40(void *);
v4sf *func_00441F70(v4sf *, v4sf *, v4sf *);

void func_0033B230(s128 *arg0) {
    /* matching device: keep both matrices aligned for quadword loads. */
    u8 sp[0x80] __attribute__((aligned(16)));
    s128 *current;
    s128 *self;
    s128 zero;
    s32 address;
    s32 i;
    s32 countOrBase;
    void *out;
    void *record;

    current = arg0;
    if (func_00346D74() == 0) {
        if (M2C_FIELD(M2C_FIELD(current, void **, 0x40), u8 *, 4) != 0) {
            func_0033B374(current);
        }
        if (M2C_FIELD(current, u8 *, 0x4C) == 0) {
            address = func_0023CE90((void *)*M2C_FIELD(M2C_FIELD(M2C_FIELD(current, void **, 0x40), void **, 0), s32 **, 4));
            func_0033A8E0(sp, M2C_FIELD(M2C_FIELD(current, void **, 0x40), void **, 0));
            i = 0;
            countOrBase = M2C_FIELD(current, s32 *, 0);
            if (countOrBase > 0) {
                self = current;
                countOrBase = address;
                do {
                    current = (s128 *)(sp + 0x40);
                    record = M2C_FIELD(self, u8 **, 0x44) + (i * 0xA0);
                    i += 1;
                    func_00441F40(current);
                    address = (s32)record + 0x60;
                    func_00441F70((v4sf *)current, (v4sf *)sp, (v4sf *)address);
                    /* matching device: extend the lifetime of address across adjacent operations. */
                    __asm__ volatile("" : "+r"(address));
                    if (M2C_FIELD(self, u8 *, 0x4D) == 0) {
                        zero = 0;
                        M2C_FIELD(sp, s128 *, 0x60) = zero;
                        M2C_FIELD(sp, s128 *, 0x50) = zero;
                        M2C_FIELD(sp, s128 *, 0x40) = zero;
                    }
                    out = (void *)((M2C_FIELD(record, s16 *, 2) * 64) + countOrBase);
                    M2C_FIELD(out, s128 *, 0) = M2C_FIELD(sp, s128 *, 0x40);
                    M2C_FIELD(out, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x50);
                    M2C_FIELD(out, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x60);
                    M2C_FIELD(out, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x70);
                } while (i < M2C_FIELD(self, s32 *, 0));
            }
        }
    }
}
