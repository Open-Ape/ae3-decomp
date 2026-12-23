#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010EFE0(void *, const void *);
extern const void *D_00631630;
void func_0010BC58(void);
void func_0010BCD0(void);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
int getPlayer(void);
void boss_Drag_construct(void *, void *, M2C_UNK, f32);
extern void *D_00631638;
extern M2C_UNK D_006C1AE8, D_006C1AF8;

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

void func_0048B4B4(void *arg0) {
    Lane lane;
    s128 position;
    f32 reference, scale, distance;
    s128 offset;
    u32 state;
    void *child;
    const void *name;

    reference = M2C_FIELD(D_00631638, f32 *, 0x94);
    state = -1U;
    scale = M2C_FIELD(D_00631638, f32 *, 0x98);
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(arg0, u32 *, 0x60);
    }
    switch (state) {
    case 0:
        name = D_00631630;
        func_0010EFE0(M2C_FIELD(arg0, void **, 0xE0), name);
        func_0010EFE0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), void **, 0xE0), name);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.0f;
        func_0010CD64(arg0 + 0xA80, 2.0f);
        break;
    case 1:
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 2.0f;
        break;
    case 2:
        func_0010CD14(arg0 + 0x1340);
        M2C_FIELD(arg0, _Bool *, 0x143B) = 1;
        func_0010CD64(arg0 + 0x13C0, 0.4f);
        func_0010CD64(arg0 + 0x2240, 0.4f);
        position = M2C_FIELD((void *)getPlayer(), s128 *, 0x30);
        lane.vec = &position;
        lane.axis = 2;
        distance = reference - read_lane(*lane.vec, lane.axis);
        if (distance >= 0.0f) {
            /* matching device: pack the two scaled coordinates into Y and Z. */
            offset = m2c_ee_vec4_bits(0.0f, distance * 0.3333333f, distance * scale * 1.5f, 0.0f);
            child = _Znwj(0x90);
            boss_Drag_construct(child, (void *)getPlayer(), 0, 1.0f);
            M2C_FIELD(child, s128 *, 0x70) = offset;
        }
        func_0010BCD0();
advance:
        func_00104470(arg0, 1);
        break;
    case 3:
        func_0010BC58();
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, _Bool *, 0x78) = 1U;
        M2C_FIELD(arg0, M2C_UNK **, 0x74) = &D_006C1AF8;
        break;
    case 4:
        M2C_FIELD(arg0, _Bool *, 0x78) = 1U;
        M2C_FIELD(arg0, M2C_UNK **, 0x74) = &D_006C1AE8;
        goto advance;
    case 5:
        func_001043E8(arg0, 2, 1);
        break;
    }
}
