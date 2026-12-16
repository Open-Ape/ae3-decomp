/* matching device: enable VU0 registers and retain the final call and epilogue with -fno-optimize-sibling-calls. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: extract the low vector word with EE sign extension. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

typedef s32 (*ReadMode)(void *);
typedef ReadMode **(*Lookup)(void **, s128);
typedef s128 (*ReadPosition)(void **);

M2C_UNK func_0031E5B8();
M2C_UNK func_0031E944();
M2C_UNK func_0031EE30();
M2C_UNK func_0031EFA8();
f32 func_00331948(f32 *);
f32 func_00332060(f32 *);
extern void **D_00697CF0;
extern s128 D_00709420;

void func_0031E360(void *self)
{
    /* The projected y coordinate and the two track names are inferred from the field accesses. */
    f32 screenY;
    f32 lower;
    f32 upper;
    f32 value;
    ReadMode **entry;
    s32 mode;
    s32 hold;
    s32 reset;
    s32 firstDone;
    s32 secondDone;
    void **target;

    entry = M2C_FIELD(*D_00697CF0, Lookup *, 8)(D_00697CF0, D_00709420);
    mode = (**entry)(entry);
    target = M2C_FIELD(self, void ***, 0x8C);
    Vec position = (Vec)M2C_FIELD(*target, ReadPosition *, 8)(target);
    Vec old = M2C_FIELD(self, Vec *, 0x3B0);
    Vec diff = __builtin_mips5900_vsub(15, position, old, old);
    f32 height = GetX((Vec)__builtin_mips5900_prot3w((Words)diff));
    screenY = M2C_FIELD(self, f32 *, 0x3FC);
    if (screenY > 1.2f) {
        if (height <= -1.5f) {
            M2C_FIELD(self, f32 *, 0x4CC) = 0.0f;
            lower = 0.9f;
            goto set_lower;
        }
        if (height <= 0.0f) {
            M2C_FIELD(self, f32 *, 0x4CC) = 0.0f;
            lower = 0.6f;
set_lower:
            M2C_FIELD(self, f32 *, 0x4D0) = lower;
        }
    } else if (screenY < 0.3f) {
        if (height > 0.0f) {
            M2C_FIELD(self, f32 *, 0x4D0) = 0.0f;
            upper = 0.75f;
            goto set_upper;
        }
        if (height == 0.0f) {
            M2C_FIELD(self, f32 *, 0x4D0) = 0.0f;
            upper = 0.5f;
set_upper:
            M2C_FIELD(self, f32 *, 0x4CC) = upper;
        }
    }

    func_0031E944(self);
    hold = 0;
    if ((mode == 0x22) || (mode == 0x24)) {
        hold = 1;
    }
    if (hold == 0) {
        M2C_FIELD(self, f32 *, 0x4CC) = (f32) (M2C_FIELD(self, f32 *, 0x4CC) * 0.98f);
        M2C_FIELD(self, f32 *, 0x4D0) = (f32) (M2C_FIELD(self, f32 *, 0x4D0) * 0.98f);
    }

    func_0031E5B8(self);
    reset = 0;
    firstDone = 1;
    value = 0.0f;
    if (!(M2C_FIELD(self, f32 *, 0x434) <= M2C_FIELD(self, f32 *, 0x430))) {
        firstDone = 0;
    }
    if (!(firstDone & 0xFF)) {
        value = M2C_FIELD(self, f32 *, 0x440);
        reset = 1;
    } else {
        secondDone = 1;
        if (!(M2C_FIELD(self, f32 *, 0x450) <= M2C_FIELD(self, f32 *, 0x44C))) {
            secondDone = 0;
        }
        if (!(secondDone & 0xFF)) {
            value = M2C_FIELD(self, f32 *, 0x45C);
            reset = 1;
        }
    }
    if (reset != 0) {
        M2C_FIELD(self, f32 *, 0x230) = value;
        M2C_FIELD(self, f32 *, 0x238) = value;
        M2C_FIELD(self, f32 *, 0x234) = value;
        M2C_FIELD(self, s32 *, 0x224) = 0;
        M2C_FIELD(self, s32 *, 0x220) = 0;
    }

    func_0031EE30(self);
    func_0031EFA8(self);
    func_00331948((f32 *)((u8 *)self + 0x498));
    func_00331948((f32 *)((u8 *)self + 0x4B0));
    func_00332060((f32 *)((u8 *)self + 0x220));
    func_00332060((f32 *)((u8 *)self + 0x23C));
    func_00332060((f32 *)((u8 *)self + 0x258));
    func_00331948((f32 *)((u8 *)self + 0x468));
    func_00331948((f32 *)((u8 *)self + 0x480));
}
