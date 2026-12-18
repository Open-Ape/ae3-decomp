#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010EFE0(u8 *, const char *);
void func_00203244(const char *);
void func_00277118(void *, u32, f32);
void func_0046AB70(void *);
extern const char D_006BD298[];
extern const char D_006BE198[];

/* The state and member roles are inferred from the accesses and calls. */
void func_0046A50C(void *self)
{
    s32 state = -1;
    void *child;
    void *before;
    void *after;

    if (M2C_FIELD(self, u8 *, 0x78) == 0 && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    if (state == 0) {
        child = M2C_FIELD(self, void **, 0x134);
        if (M2C_FIELD(child, s32 *, 0x58) != 1) {
            func_0010EFE0(M2C_FIELD(child, u8 **, 0xE0), D_006BD298);
            func_00277118(M2C_FIELD(child, void **, 0xE0), 0, 0.2f);
            func_001043E8(child, 1, 1);
        }
        func_0046AB70(M2C_FIELD(self, void **, 0x140));
        before = M2C_FIELD(self, void **, 0x138);
        func_00203244(D_006BE198);
        after = M2C_FIELD(self, void **, 0x138);
        M2C_FIELD(before, _Bool *, 0x12B) = 1;
        M2C_FIELD(before, s32 *, 0x13C) = 0;
        M2C_FIELD(after, u8 *, 0x128) = 0;
        M2C_FIELD(after, f32 *, 0x12C) = 100.0f;
        M2C_FIELD(after, s32 *, 0x13C) = 0;
        func_00104470(self, 1);
    }
}
