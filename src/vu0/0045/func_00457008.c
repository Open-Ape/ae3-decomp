#include "common.h"
#include "m2c_macros.h"
void func_00104434();
void func_00104470();
s128 func_001063BC();
s128 func_0010694C(s128, s128, f32);
void func_0010CD14();
void func_0010EFE0();
void * BulletEntity_006AEAB8_create();
typedef struct { s128 a,b; } Name;
Name Octaword_fromText(const char *);
extern M2C_UNK D_006BA930;
extern M2C_UNK D_006BA938;
extern M2C_UNK D_006BAAE0;
extern M2C_UNK D_006BAFA0;

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
#define MULT(v,k) ((s128)__builtin_mips5900_vmulf(15, (v4sf)(v), (k), (v4sf)(v)))
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }

/* matching device: pack float pairs in the EE vector lanes. */
static inline s128 MakeVector(f32 x, f32 y, f32 z, f32 w) {
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

void func_00457008(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    /* matching device: keep the division operands in their retail registers. */
    register f32 difference asm("$f0");
    f32 delay;
    /* matching device: keep the division operands in their retail registers. */
    register f32 duration asm("$f1");
    s128 position;
    u32 state;
    u32 step;

    step = -1U;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        step = M2C_FIELD(arg0, u32 *, 0x60);
    }
    switch (step) {
    case 0:
        func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BA938);
        func_0010CD14(arg0 + 0x170);
        M2C_FIELD(arg0, f32 *, 0x2FC) = 0.0f;
        difference = -M2C_FIELD(arg0, f32 *, 0x2F4);
        duration = 0.4f;
        /* matching device: schedule the two division inputs together. */
        __asm__("" : "+f"(difference), "+f"(duration));
        M2C_FIELD(arg0, f32 *, 0x2F8) = duration;
        M2C_FIELD(arg0, f32 *, 0x300) = (f32) (difference / duration);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
        M2C_FIELD(arg0, _Bool *, 0x78) = 1U;
        break;
    case 1:
        func_00104470(arg0, 1);
        delay = 1.0f;
block_13:
        M2C_FIELD(arg0, f32 *, 0x6C) = delay;
        break;
    case 2:
    case 3:
        func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BAAE0);
        func_0010CD14(arg0 + 0x1F0);
        position = EE_vadd_xyzw(EE_vadd_xyzw((s128) M2C_FIELD(arg0, s128 *, 0xF0), MULT(M2C_FIELD(arg0, s128 *, 0x100), 20.0f)), EE_qmtc2_ni(MakeVector(0.0f, 15.5f, 0.0f, 0.0f)));
        *(Name *)(sp) = Octaword_fromText((const char *)&D_006BAFA0);
        BulletEntity_006AEAB8_create(sp, &D_006BAFA0, EE_qmfc2_ni(position), M2C_FIELD(arg0, s128 *, 0x100), arg0);
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
        M2C_FIELD(arg0, _Bool *, 0x78) = 1U;
        func_00104470(arg0, 1);
        delay = 0.8f;
        goto block_13;
    case 4:
        func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BA930);
        func_0010CD14(arg0 + 0x270);
        f32 low = -10.0f;
        difference = low - M2C_FIELD(arg0, f32 *, 0x2F4);
        M2C_FIELD(arg0, f32 *, 0x2FC) = low;
        /* matching device: compute the difference before loading the duration. */
        __asm__("" : "+f"(difference));
        duration = 0.6f;
        /* matching device: keep the lower endpoint live with the division inputs. */
        __asm__("" : "+f"(low), "+f"(duration), "+f"(difference));
        M2C_FIELD(arg0, f32 *, 0x2F8) = duration;
        M2C_FIELD(arg0, f32 *, 0x300) = (f32) (difference / duration);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
        M2C_FIELD(arg0, _Bool *, 0x78) = 1U;
        break;
    case 5:
        func_00104434(arg0, 0);
        delay = M2C_FIELD(arg0, f32 *, 0x164);
        goto block_13;
    case 6: break;
    }
    state = M2C_FIELD(arg0, u32 *, 0x60);
    if ((s32) state < 2) return;
    if ((s32) state < 4) {
        M2C_FIELD(arg0, s128 *, 0x100) = func_0010694C(M2C_FIELD(arg0, s128 *, 0x100), func_001063BC(M2C_FIELD(arg0, s128 *, 0xF0)), M2C_FIELD(arg0, f32 *, 0x168));
    }
}
