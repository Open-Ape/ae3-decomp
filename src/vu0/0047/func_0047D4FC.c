#include "common.h"
#include "m2c_macros.h"

void func_00104470(void *, s32);
s32 func_00271764(void);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void func_00371424(s32 *, s32, s32);
void func_0047D9E0(void *);
extern M2C_UNK D_006C02D0;

typedef float v4sf __attribute__((vector_size(16)));

void func_0047D4FC(void *arg0) {
    Name key;
    v4sf delta;
    v4sf position;
    s32 handle;
    s32 state;

    state = -1;
    if (M2C_FIELD(arg0, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            state = M2C_FIELD(arg0, s32 *, 0x60);
        }
    }
    switch (state) {
    /* matching device: keep the upper bound in the state dispatch. */
    case 2: break;
    case 0:
        handle = func_00271764();
        key = Octaword_fromText((const char *)&D_006C02D0);
        func_00371424((s32 *)handle, (s32)&key, 1);
        position = M2C_FIELD(arg0, v4sf *, 0x140);
        delta = __builtin_mips5900_vsub(15, position, M2C_FIELD(arg0, v4sf *, 0x7B0), position);
        M2C_FIELD(arg0, v4sf *, 0x7D0) = position;
        M2C_FIELD(arg0, f32 *, 0x7C0) = 10.0f;
        M2C_FIELD(arg0, v4sf *, 0x7E0) = __builtin_mips5900_vmulf(15, delta, 0.099999994f, delta);
        func_00104470(arg0, 1);
        break;
    case 1:
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
        break;
    }
    func_0047D9E0(arg0);
}
