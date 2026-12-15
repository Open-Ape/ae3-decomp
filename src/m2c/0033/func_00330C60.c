#include "common.h"
#include "m2c_macros.h"
s32 func_002B803C();
void func_002B8044();
s32 func_002B8138();
s32 func_002B82FC();
void func_003238F0();
s32 func_00323908();
void func_00323920();
s32 func_0032392C();
s32 func_00323B0C();
void func_00323B34();
void func_00323B78();
s32 func_00330BD8();
void func_00331540();
s32 func_003439A0();
void func_00349B2C();
extern s32 D_006A331C;
extern M2C_UNK D_0070DD70;

s32 func_00330C60(void *self, u8 allow) {
    s32 slot = -1;
    void *p = M2C_FIELD(self, void **, 4);
    s32 state, id;
    if (!(M2C_FIELD(p, s32 *, 0x48C) & 0x200)) {
        if (func_003439A0(p, 15))
            slot = 0;
        else if (func_003439A0(p, 16))
            slot = 1;
        else if (func_003439A0(p, 17))
            slot = 2;
        else if (func_003439A0(p, 18))
            slot = 3;
    }
    if (slot != -1) {
        state = D_006A331C;
        id = func_00323908(self, slot);
        M2C_FIELD(p + slot * 4, s32 *, 0x440) = 0;
        M2C_FIELD(p, f32 *, 0x914) = 0.2f;
        if (id != 14) {
            if (id != 0) {
                if (func_0032392C(self) != slot) {
                    s32 old = func_00323908(self, func_0032392C(self));
                    if (func_00323B0C(self)) {
                        if (func_00323908(self, slot) == old)
                            func_00323B34(self);
                        else
                            func_00323B78(self);
                    }
                    func_00323920(self, slot);
                    M2C_FIELD(self, s32 *, 0x34) = slot;
                    if (M2C_FIELD(self, s32 *, 0x10) != id) {
                        func_00349B2C(p + 0x3D0, &D_0070DD70);
                        func_00331540(self, id);
                        return 1;
                    }
                } else if (allow && func_00330BD8(self) && !func_002B803C(state)) {
                    M2C_FIELD(self, s32 *, 0x14) = func_00323908(self, slot);
                    func_002B8044(state, slot);
                } else if (func_00323B0C(self) && func_002B8138(state)) {
                    s32 next = func_002B82FC(state);
                    func_003238F0(self, slot, next);
                    func_00331540(self, next);
                    return 1;
                }
            }
        }
    }
    return 0;
}
