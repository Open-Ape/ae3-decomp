#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCPS_15096
/* matching device: -mvu0-use-vf1-vf31 (the flags of this folder) for the vector arithmetic of this version. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* The result of the segment test: the point and, at 0x2C, whether anything was hit. */
typedef struct {
    s128 point;
    u8 pad10[0x1C];
    u8 hit;
} SegmentHit;

typedef struct {
    u8 pad0[0x30C];
    s32 field30C;
    u8 pad310[0x80];
    s128 pos;
    u8 pad3A0[0x60];
    s128 origin;
    u8 pad410[0x60];
    u8 field470;
    u8 pad471[0xF];
    s128 safe;
} Walker;

void func_0029023C(SegmentHit *, s128, s128, s32, s32, s32);
void *func_001E11E8(const char *);
void *func_003704E8(void *);
void func_001E0D74(void *, const char *, ...);

static inline s128 add(s128 a, s128 b) {
    Vec sum;
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, sum);
}

static inline s128 subtract(s128 a, s128 b) {
    Vec difference;
    return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, difference);
}

/* Lifts the position until the way to it from the origin is free, then puts it back on the ground. */
void func_005BC874(Walker *self) {
    if (self->field30C != 0 && self->field470 != 0) {
        s128 pos = self->pos;
        s32 count = 0;
        SegmentHit result;
        for (;;) {
            s128 step = m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 0.0f);
            func_0029023C(&result, add(self->origin, step), pos, 0, 0, 0);
            if (!result.hit || count >= 100) {
                break;
            }
            ++count;
            pos = add(pos, step);
        }
        func_001E0D74(func_003704E8(func_001E11E8("trap")), "failsafe:%d\n", count);
        if (count > 0) {
            func_0029023C(&result, pos, subtract(pos, m2c_ee_vec4_bits(0.0f, 30.0f, 0.0f, 0.0f)), 0, 0, 0);
            if (result.hit) {
                pos = result.point;
            }
        }
        self->safe = pos;
    }
}
#else
M2C_UNK func_001E0D74(); /* extern */
s32 func_001E11E8();                       /* extern */
M2C_UNK func_0029023C(); /* extern */
s32 func_003704E8();                             /* extern */
extern M2C_UNK (*D_006B46F8)(void *, M2C_UNK);

void func_005BC874(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x30C) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x470) != 0) {
            M2C_FIELD(arg0, s128 *, 0x480) = (s128) M2C_FIELD(arg0, s128 *, 0x390);
        }
    }
}
#endif
