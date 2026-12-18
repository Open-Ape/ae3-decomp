#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

typedef struct { s32 first, second; } Pair;
extern const Pair D_0070F1B0;
extern s128 D_0070F1A0;
extern char D_006B3008[];
extern f32 D_00635488;
extern f32 D_0069720C;
extern void *D_00697210;

void *_Znwj(u32);
s32 func_0029157C(void);
void func_002918DC(s32, s32);
void func_00336ECC(void *);
s32 func_00337CC4(void *);
s32 func_00343800(void *);

/* matching device: use the EE maximum to clamp the timer at zero. */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

void *func_00337B90(void *self)
{
    s128 key;
    s32 handle;
    void *manager;
    void *owner;

    owner = M2C_FIELD(self, void **, 0x20);
    manager = D_00697210;
    if (D_0069720C > 0.0f) {
        D_0069720C = Max(0.0f, (f32) (D_0069720C - D_00635488));
    }
    key = D_0070F1A0;
    if (EQ128((s128) M2C_FIELD(M2C_FIELD(self, void **, 0x24), s128 *, 0x10), key) != 0) {
        handle = func_0029157C();
        M2C_FIELD(manager, s8 *, 0x1D4) = 0;
        func_002918DC(handle, 4);
        goto noState;
    }
    func_00336ECC(manager);
    /* matching device: finish the manager update before testing the owner. */
    __asm__ volatile("" ::: "memory");
    if (func_00337CC4(owner) != 0) {
        void *p = _Znwj(0x70);
        M2C_FIELD(p, u8 *, 0x28) = 0;
        M2C_FIELD(p, u8 *, 0x29) = 0;
        M2C_FIELD(p, u8 *, 0x2A) = 0;
        /* matching device: load the two state words into t5 and t6 before copying the key. */
        register s32 first asm("t5") = D_0070F1B0.first;
        register s32 second asm("t6") = D_0070F1B0.second;
        /* matching device: retain the table in t7 through the state byte load. */
        register char *vt asm("t7") = D_006B3008;
        u8 state = M2C_FIELD(owner, u8 *, 0x850);
        M2C_FIELD(p, s128 *, 0x10) = key;
        M2C_FIELD(p, void **, 0) = vt;
        M2C_FIELD(p, s32 *, 0x2C) = first;
        M2C_FIELD(p, s32 *, 0x30) = second;
        M2C_FIELD(p, f32 *, 0x34) = 0;
        M2C_FIELD(p, u8 *, 0x60) = state;
        M2C_FIELD(p, void **, 0x20) = owner;
        M2C_FIELD(p, s32 *, 0x24) = 0;
        M2C_FIELD(p, u8 *, 0x61) = func_00343800(owner);
        return p;
    }
noState:
    return 0;
}
