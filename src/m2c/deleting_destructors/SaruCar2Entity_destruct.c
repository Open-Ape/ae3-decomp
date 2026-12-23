/* matching device: -fno-optimize-sibling-calls; always_inline, register pin s0 */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();
M2C_UNK func_0046327C();
M2C_UNK func_004632AC();
M2C_UNK func_005DFCE0();
M2C_UNK func_005DFD50();
extern s32 D_006999C4;
extern void *Entity_vtable;
extern M2C_UNK D_006A3298;
extern void *SaruCar2Entity_vtable;
extern void _ZdlPv(void *);

static __inline__ __attribute__((always_inline)) void destroy(void *arg0) {
    s32 temp_t7_2;
    s32 temp_t7_3;
    register void ***temp_s0 asm("s0");
    void ***temp_t6;
    void **temp_t7;

    M2C_FIELD(arg0, void ***, 0) = &SaruCar2Entity_vtable;
    temp_t6 = M2C_FIELD(arg0, void ****, 0x2E0);
    if (temp_t6 != NULL) {
        func_0041A3B0(temp_t6);
    }
    func_005DFCE0(M2C_FIELD(arg0, s32 *, 0x1A0), M2C_FIELD(arg0, s32 *, 0x1A4), 0);
    temp_s0 = M2C_FIELD(arg0, void ****, 0x1B4);
    if (temp_s0 != NULL) {
        temp_t7 = *temp_s0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0xBB0) = &D_006A3298;
    D_006999C4 -= 1;
    func_0046327C(M2C_FIELD(arg0, void **, 0x2C4), M2C_FIELD(arg0, void **, 0x2C8), 0);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x2C4);
    func_004632AC(temp_t7_2, (s32) (M2C_FIELD(arg0, s32 *, 0x2CC) - temp_t7_2) >> 4);
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x1A0);
    func_005DFD50(temp_t7_3, (s32) (M2C_FIELD(arg0, s32 *, 0x1A8) - temp_t7_3) >> 2);
    M2C_FIELD(arg0, void ***, 0) = &Entity_vtable;
}

void SaruCar2Entity_destruct(void *arg0) {
    destroy(arg0);
}

void SaruCar2Entity_delete(void *arg0) {
    destroy(arg0);
    _ZdlPv(arg0);
}
