#include "common.h"
#include "m2c_macros.h"

/* Field names inferred from the state dispatch and the initialization calls. */
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010A73C(char *, s32);
void func_0010A744(char *, s32);
void func_0010CD14(void **);
void func_0010EFE0(u8 *, const char *);
extern const char D_006C3030[];

void func_00495748(void *self)
{
    void *part;
    s32 state;

    state = -1;
    part = self + 0x26D0;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case 0:
        func_0010A73C(part, 0);
        func_0010A744(part, 0);
        func_00104470(self, 1);
        func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006C3030);
        M2C_FIELD(self, s32 *, 0x74) = 0;
        M2C_FIELD(self, _Bool *, 0x78) = 1U;
        func_0010CD14(self + 0x1870);
        return;
    case 1:
        func_001043E8(self, 7, 1);
        return;
    }
}
