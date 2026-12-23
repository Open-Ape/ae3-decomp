/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: keep the VU constant vector in its hardware register. */
register v4sf vz asm("vf0");

/* matching device: give the forward vector and its squared length separate VU registers. */
static inline v4sf forward_unit(v4sf v) {
    register v4sf t asm("vf2") = __builtin_mips5900_vmul(15, v, v, v);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    __asm__("" : "+j"(t));
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, t, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
}

static inline v4sf delta_unit(v4sf horizontal, v4sf goal) {
    v4sf t = __builtin_mips5900_vmul(15, horizontal, horizontal, horizontal);
    /* matching device: keep the goal live in vf3 until the horizontal delta has reached vf4. */
    __asm__("" : "+j"(t) : "j"(horizontal), "j"(goal));
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, t, 1));
    return __builtin_mips5900_vmulf(15, horizontal, q, horizontal);
}

/* matching device: clear the vertical component with a packed word interleave. */
static inline v4sf flat(s128 x) {
    s128 lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(x));
    return (v4sf)m2c_ee_pcpyld(m2c_ee_pcpyud(x, x), lo);
}

/* matching device: clamp with the EE floating point instructions. */
static inline f32 clamp(f32 x, f32 lo, f32 hi) {
    __asm__("max.s %0,%1,%2" : "=f"(x) : "f"(x), "f"(lo));
    __asm__("min.s %0,%1,%2" : "=f"(x) : "f"(x), "f"(hi));
    return x;
}

/* Call signatures and object offsets inferred from the argument registers and field accesses. */
int getPlayer(void);
s32 func_0023CE90(void *);
M2C_UNK func_0025F5DC(void *, s32);
void *func_00275FF8(void *);
int func_00276148(void *);
M2C_UNK func_002767F4(void *);
s32 func_00276B68(void *, const void *, s32, s32, f32);
f32 func_002773D4(void *, s32, s32);
void func_002782E0(void *);
s32 func_003391EC(void);
s32 func_0035E55C(u8);
void func_00389540(s32, void *, s32);
void func_00389560(M2C_UNK, void *, M2C_UNK *, M2C_UNK, f32);
void func_00441F40(void *);
void *func_00441F70(void *, void *, void *);
void func_00619068(void *);
extern f32 D_00635488;
extern s32 D_006499AC;
extern M2C_UNK D_0071DE30;

void TravelDemoManagerEntity_006B7198_update(void *self) {
    u8 sp[0x90] __attribute__((aligned(16)));
    f32 time;
    f32 limit;
    s128 *matrix;
    s32 id;
    s32 matrixId;
    void *object;
    void *transform;

    func_002782E0(M2C_FIELD(self, void **, 0x98));
    id = M2C_FIELD(M2C_FIELD(self, void **, 0x98), s32 *, 0xFC);
    if (func_0035E55C(1) != 0) {
        time = M2C_FIELD(self, f32 *, 0x5C) + D_00635488;
        M2C_FIELD(self, f32 *, 0x5C) = time;
        if ((time > 1.2f) || (time < 0.6f)) {
            M2C_FIELD(self, f32 *, 0x5C) = 0.6f;
        }
    } else {
        M2C_FIELD(self, f32 *, 0x5C) = 0.0f;
    }
    func_00389540(0, M2C_FIELD(self, void **, 0x98), 1);
    func_00389560(0, M2C_FIELD(self, void **, 0x98), &D_0071DE30, 2, M2C_FIELD(self, f32 *, 0x5C));
    func_0025F5DC(sp, id);
    limit = M2C_FIELD(M2C_FIELD(self, void **, 0x98), f32 *, 0x100);
    void **handle = M2C_FIELD(sp, void ***, 0);
    if (M2C_FIELD(*handle, f32 (**)(void **), 0x18)(handle) <= limit) {
        object = M2C_FIELD(self, void **, 0x98);
        if (func_00276B68(object, self + 0x70, 0, 0, 0.0f) != 0) {
            func_002767F4(object);
        }
        func_002773D4(object, 0, 0);
        M2C_FIELD(M2C_FIELD(self, void **, 0x98), _Bool *, 0xF0) = 1;
    }
    /* matching device: keep the inactive path out of line. */
    if (__builtin_expect(!M2C_FIELD(self, u8 *, 0x94), 1)) {
        transform = func_00275FF8(M2C_FIELD(self, void **, 0x98));
        M2C_FIELD(sp, s128 *, 0x10) = M2C_FIELD(transform, s128 *, 0);
        M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(transform, s128 *, 0x10);
        M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(transform, s128 *, 0x20);
        M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(transform, s128 *, 0x30);
        matrixId = func_00276148(M2C_FIELD(self, void **, 0x98));
        s128 target = M2C_FIELD((void *)getPlayer(), s128 *, 0x30);
        void *other = (void *)func_003391EC();
        if (other && D_006499AC == 3) target = M2C_FIELD(other, s128 *, 0x30);
        func_00619068(self);
        matrix = (void *)func_0023CE90((void *)matrixId) + (M2C_FIELD(self, s32 *, 0xA4) << 6);
        func_00441F40(sp + 0x50);
        func_00441F70(sp + 0x50, sp + 0x10, matrix);
        /* matching device: separate the flattened axis in vf1 from the normalized result in vf2. */
        register v4sf axis asm("vf1") = flat(M2C_FIELD(sp, s128 *, 0x70));
        register v4sf forward asm("vf2") = forward_unit(axis);
        __asm__("" : "+j"(forward) : : "memory");
        /* matching device: transfer the goal into vf3 before loading the origin into vf1. */
        register v4sf goal asm("vf3") = (v4sf)target;
        __asm__("" : "+j"(goal) : "j"(forward) : "memory");
        register v4sf origin asm("vf1") = M2C_FIELD(sp, v4sf *, 0x40);
        __asm__("" : "+j"(origin));
        v4sf delta = __builtin_mips5900_vsub(15, goal, origin, goal);
        v4sf horizontal = flat((s128)delta);
        /* matching device: use vf1 for the normalized delta in the cross product. */
        register v4sf dir asm("vf1") = delta_unit(horizontal, goal);
        v4sf cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(forward, dir), dir, forward);
        f32 y;
        /* matching device: extract the rotated Y lane as a scalar. */
        __asm__("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w((s128)cross)));
        if (y > 0.02f) {
            M2C_FIELD(self, f32 *, 0x90) += clamp((y - 0.02f) * 0.5f, 0, 0.02f);
        } else if (y < -0.02f) {
            M2C_FIELD(self, f32 *, 0x90) += clamp((y + 0.02f) * 0.5f, -0.02f, 0);
        }
        M2C_FIELD(self, f32 *, 0x90) = clamp(M2C_FIELD(self, f32 *, 0x90), -0.5235986114f, 0.5235986114f);
    } else {
        M2C_FIELD(self, f32 *, 0x90) = 0.0f;
    }
    handle = M2C_FIELD(sp, void ***, 0);
    if (handle != NULL) {
        M2C_FIELD(*handle, void (**)(void **), 4)(handle);
    }
}
