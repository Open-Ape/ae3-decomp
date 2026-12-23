#include "common.h"
#include "m2c_macros.h"
void func_00103F8C(s32, s32);
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_00108990(M2C_UNK *, f32);
void func_0010CD14(void **);
typedef struct { s128 a, b; } Name;
void *entities_find_0020B130(const Name *);
Name Octaword_fromText(const char *);
extern M2C_UNK D_006C00D0;
extern M2C_UNK D_006C0100;

void func_0047D3B8(void *arg0) {
    /* matching device: keep the second name at stack offset 0x20. */
    Name scratch, key;
    s32 state;

    state = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (state) {
    /* matching device: keep the upper bound in the state dispatch. */
    case 2: break;
    case 0:
        func_0010CD14(arg0 + 0x340);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 1.0f;
        break;
    case 1:
        M2C_FIELD(arg0, _Bool *, 0x79) = 0;
        M2C_FIELD(arg0, _Bool *, 0x7A) = 0;
        func_00103F8C((s32)arg0, M2C_FIELD(arg0, s32 *, 0xDC));
        func_0010CD14(arg0 + 0x520);
        func_0010CD14(arg0 + 0x4A0);
        func_0010CD14(arg0 + 0x6A0);
        func_0010CD14(arg0 + 0x720);
        M2C_FIELD(arg0, s32 *, 0xDC) = 0;
        M2C_FIELD(arg0, s32 *, 0x828) = 0;
        func_001043E8(arg0, 3, 1);
        func_00108990(&D_006C00D0, 2.0f);
        key = Octaword_fromText((const char *)&D_006C0100);
        if (M2C_FIELD(entities_find_0020B130(&key), s32 *, 0x58) != 2) {
            key = Octaword_fromText((const char *)&D_006C0100);
            func_001043E8(entities_find_0020B130(&key), 1, 1);
        }
        break;
    }
}
