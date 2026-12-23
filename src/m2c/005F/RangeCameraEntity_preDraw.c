/* The three buffer ranges and object fields are inferred from their uses. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

int getPlayer(void);
void func_0028572C(s32, s128, s32, s128, s32, s32);
typedef struct { s128 r[4]; } Matrix;
/* matching device: pass the quaternion as its raw quadword to keep the load after the guard. */
Matrix *func_00359E74(Matrix *, s128);
void EntityStateMachine_preDraw(void **);
void func_00379EF8(void *, s128, u8);
u8 func_00381A78(void **);
void func_00381ACC(void *);
void func_00441F40(void *);
_Bool func_005F875C(void *);
void *memmove(void *, const void *, u32);

typedef int v4si __attribute__((vector_size(16)));
/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define EE_ppacw(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })
static inline s128 MakeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = EE_ppacw(y, x);
    s128 zw = EE_ppacw(w, z);
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

void RangeCameraEntity_preDraw(void *self)
{
    u8 scratch[0x80] __attribute__((aligned(16)));
    s128 color;
    s128 rotation;
    s128 identity;
    s32 firstEnd;
    s32 thirdEnd;
    s32 firstBegin;
    s32 secondEnd;
    void *state;
    s32 secondBegin;
    s32 thirdBegin;
    s32 empty;
    void *target;

    state = self + 0x10E8;
    func_00381ACC(state);
    if (M2C_FIELD(self, u8 *, 0x10D0) == 0) {
        M2C_FIELD(self, s128 *, 0x1080) = (s128) M2C_FIELD(getPlayer(), s128 *, 0x30);
        identity = MakeVector(0.0f, 0.0f, 0.0f, 1.0f);
        M2C_FIELD(self, s128 *, 0x1090) = identity;
        M2C_FIELD(self, _Bool *, 0x10D0) = 1U;
    }
    if (M2C_FIELD(self, u8 *, 0x10A0) == 0) {
        EntityStateMachine_preDraw(M2C_FIELD(self, void ***, 0xF8C));
    }
    rotation = M2C_FIELD(self, s128 *, 0xF50);
    func_00441F40(&M2C_FIELD(scratch, M2C_UNK *, 0x40));
    Matrix *m = func_00359E74((Matrix *)(scratch + 0x40), rotation);
    /* matching device: copy the returned matrix one quadword at a time. */
    ((Matrix *)scratch)->r[0] = m->r[0];
    ((Matrix *)scratch)->r[1] = m->r[1];
    ((Matrix *)scratch)->r[2] = m->r[2];
    ((Matrix *)scratch)->r[3] = m->r[3];
    if (M2C_FIELD(self, u8 *, 0x10A0) == 0) {
        /* matching device: compare the two halves of the key with the EE helper. */
        empty = 0;
        if (EQ128_ZERO((s128) M2C_FIELD(self, s128 *, 0xC0)) != 0) {
            /* matching device: check the high half with the same MMI zero test. */
            empty = EQ128_ZERO((s128) M2C_FIELD(self, s128 *, 0xD0)) != 0;
        }
        if (((empty ^ 1) != 0) && (M2C_FIELD(self, u8 *, 0x10DC) != 0) && (func_00381A78(state) != 0) && (func_005F875C(self) != 0)) {
            func_0028572C(1, M2C_FIELD(self, s128 *, 0xF40), (s32)scratch, M2C_FIELD(self, s128 *, 0xF60), (s32)self, 0);
        }
    }
    if (M2C_FIELD(self, u8 *, 0x10A0) == 1) {
        EntityStateMachine_preDraw(M2C_FIELD(self, void ***, 0x10A8));
    }
    firstBegin = M2C_FIELD(self, s32 *, 0x10AC);
    firstEnd = M2C_FIELD(self, s32 *, 0x10B0);
    M2C_FIELD(self, _Bool *, 0xF70) = 0;
    memmove((void *)firstBegin, (const void *)firstEnd, 0);
    secondBegin = M2C_FIELD(self, s32 *, 0x10B8);
    secondEnd = M2C_FIELD(self, s32 *, 0x10BC);
    M2C_FIELD(self, s32 *, 0x10B0) = (s32) (M2C_FIELD(self, s32 *, 0x10B0) - (((s32) (firstEnd - firstBegin) >> 2) * 4));
    memmove((void *)secondBegin, (const void *)secondEnd, 0);
    thirdBegin = M2C_FIELD(self, s32 *, 0x10C4);
    thirdEnd = M2C_FIELD(self, s32 *, 0x10C8);
    M2C_FIELD(self, s32 *, 0x10BC) = (s32) (M2C_FIELD(self, s32 *, 0x10BC) - (((s32) (secondEnd - secondBegin) >> 2) * 4));
    memmove((void *)thirdBegin, (const void *)thirdEnd, 0);
    target = M2C_FIELD(self, void **, 0x1004);
    M2C_FIELD(M2C_FIELD(self, void **, 0x1000), void **, 0x8C) = target;
    M2C_FIELD(target, s128 *, 0x10) = (s128) M2C_FIELD(self, s128 *, 0x1010);
    M2C_FIELD(target, s128 *, 0x20) = (s128) M2C_FIELD(self, s128 *, 0x1020);
    M2C_FIELD(self, s32 *, 0x10C8) = (s32) (M2C_FIELD(self, s32 *, 0x10C8) - (((s32) (thirdEnd - thirdBegin) >> 2) * 4));
    M2C_FIELD(target, s128 *, 0x30) = (s128) M2C_FIELD(self, s128 *, 0x1030);
    color = MakeVector(1.0f, 1.0f, 0.0f, 1.0f);
    M2C_FIELD(self, _Bool *, 0xF78) = M2C_FIELD(self, _Bool *, 0xF88);
    M2C_FIELD(target, s128 *, 0x40) = (s128) M2C_FIELD(self, s128 *, 0x1040);
    M2C_FIELD(target, s128 *, 0x50) = (s128) M2C_FIELD(self, s128 *, 0x1050);
    M2C_FIELD(target, s128 *, 0x60) = (s128) M2C_FIELD(self, s128 *, 0x1060);
    M2C_FIELD(target, s128 *, 0x70) = (s128) M2C_FIELD(self, s128 *, 0x1070);
    func_00379EF8(self + 0x1010, color, 0);
}
