#include "common.h"
#include "m2c_macros.h"

/* The two names passed to the state helper occupy adjacent 32-byte slots. */
typedef struct { s128 q[2]; } Name;
void func_00104470(void *, s32);
f32 func_0010B0D4(s32, s32);
void func_0010CD14(void **);
void func_002082CC(const Name *, const Name *);
Name Octaword_fromText(const char *);
extern const char D_006BC698[], D_006BC6A8[];

void func_0045ECB0(void *self)
{
    Name second, first;
    f32 duration;
    f32 limit;
    s32 state;
    void *part;

    state = -1;
    /* matching device: constrain the lifetime of self. */
    __asm__("" : "+r"(self));
    duration = func_0010B0D4(0, 7) * 0.03333333f;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case 0:
        if ((M2C_FIELD(self, s32 *, 0x58) - 1) != M2C_FIELD(self, s32 *, 0x5C)) {
            func_0010CD14(self + 0x870);
            func_0010CD14(self + 0x950);
        }
        part = M2C_FIELD(self, void **, 0x134);
        M2C_FIELD(M2C_FIELD(part, void **, 0x124), f32 *, 0x24) = duration;
        M2C_FIELD(part, f32 *, 0x150) = 3.4028235e38f;
        M2C_FIELD(part, f32 *, 0x154) = 3.4028235e38f;
        func_00104470(self, 1);
        break;
    case 2:
        first = Octaword_fromText(D_006BC698);
        second = Octaword_fromText(D_006BC6A8);
        func_002082CC(&first, &second);
        func_00104470(self, 1);
        break;
    case 1:
        limit = M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x134), void **, 0x124), f32 *, 0x24);
        if (func_0010B0D4(9, 0) <= limit) {
            /* matching device: separate the branch from the state change. */
            __asm__ volatile("" ::: "t7");
            func_00104470(self, 1);
            M2C_FIELD(self, f32 *, 0x6C) = 1.0f;
        }
        break;
    }
}
