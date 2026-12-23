/* matching device: enable VU0 arithmetic for the position updates. */
#include "common.h"
#include "m2c_macros.h"
void func_001043E8();
void func_0010CD14();
void func_0010CD9C();
/* Retail passes the whole scale vector. The callee ignores this argument. */
void *func_00165494(void *, s128 *, s128, s128, s128);
M2C_UNK func_00165578();
void Entity_kill();
typedef struct { s128 a,b; } Name;
Name Octaword_fromText(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044BD5C(u128, s32);
s32 func_0048E500(void *);
extern u8 D_00631690;
extern M2C_UNK D_006C1B38;

/* The selector keeps the vector address and its lane number on the stack. */
typedef struct { s128 *vec; s32 axis; } Lane;

static inline f32 read_lane(s128 v, s32 index)
{
    s128 shifted;
    f32 f;
    /* matching device: select a lane using the EE shift register. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
            : "=r"(shifted) : "r"(index * 4), "r"(v));
    /* matching device: read the low word of the selected lane. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(shifted));
    return f;
}

typedef float Vec __attribute__((vector_size(16)));

void boss_Rock_doUpdate(void *arg0) {
    Lane z;
    u8 handle[16] __attribute__((aligned(16)));
    Name name;
    Lane y;
    s128 position;
    s32 state;

    if (M2C_FIELD(arg0, f32 *, 0x334) >= 20.0f) {
        if (M2C_FIELD(arg0, u8 *, 0x330) == 0) {
            func_0010CD14(arg0 + 0x250);
            M2C_FIELD(arg0, _Bool *, 0x330) = 1U;
        }
    }
    if (M2C_FIELD(arg0, f32 *, 0x334) <= 10.0f) {
        if (M2C_FIELD(arg0, u8 *, 0x330) == 1) {
            func_0010CD9C(arg0 + 0x250);
            M2C_FIELD(arg0, _Bool *, 0x330) = 0U;
        }
    }
    state = M2C_FIELD(arg0, s32 *, 0x58);
    switch (state) {
    case 0:
        func_0048E500(arg0);
        break;
    case 1: {
        z.vec = &M2C_FIELD(arg0, s128 *, 0xF0);
        z.axis = 2;
        if (func_0044BD5C(*z.vec, z.axis) > 680.0f) {
            func_0010CD9C(arg0 + 0x250);
            name = Octaword_fromText((const char *)&D_006C1B38);
            s128 base = M2C_FIELD(arg0, s128 *, 0xF0);
            Vec offset = (Vec)func_0044BD3C(0.0f, 10.0f, 0.0f, 0.0f);
            s128 point = (s128)__builtin_mips5900_vadd(15, (Vec)base, offset, offset);
            s128 scale = func_0044BD3C(1.5f, 1.5f, 1.5f, 0.0f);
            s128 axis = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
            /* matching device: form the output address in a0 first. */
            register void *out asm("a0") = handle;
            /* matching device: pass the temporary name in a1. */
            register Name *key asm("a1") = &name;
            /* matching device: keep the argument moves in order. */
            __asm__("" : "+r"(key) : "r"(out));
            func_00165494(out, &key->a, point, scale, axis);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0xDC), s8 *, 0x30) = 0;
            func_001043E8(arg0, 2, 1);
        }
        Vec velocity = (Vec)func_0044BD3C(0.0f, 0.0f, M2C_FIELD(arg0, f32 *, 0x334) * M2C_FIELD(arg0, f32 *, 0x120), 0.0f);
        Vec current = M2C_FIELD(arg0, Vec *, 0xF0);
        M2C_FIELD(arg0, Vec *, 0xF0) = __builtin_mips5900_vadd(15, current, velocity, current);
        M2C_FIELD(arg0, f32 *, 0x334) *= 0.9f;
        break;
    }
    case 2:
        break;
    }
    position = M2C_FIELD(arg0, s128 *, 0x30);
    y.vec = &position;
    y.axis = 1;
    if (read_lane(*y.vec, y.axis) <= -2000.0f) {
        Entity_kill(arg0);
    }
    if (D_00631690 != 0) {
        func_0010CD9C(arg0 + 0x250);
        Entity_kill(arg0);
        name = Octaword_fromText((const char *)&D_006C1B38);
        func_00165578(handle, &name, M2C_FIELD(arg0, s128 *, 0xF0));
    }
}
