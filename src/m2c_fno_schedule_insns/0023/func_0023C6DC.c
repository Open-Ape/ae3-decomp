#include "common.h"
#include "m2c_macros.h"
void _ZN8Animator19reservePostureArrayEi(void *, s32);
void *_Znwj(u32);
void func_0023AF08(void *, void *);
void func_0023B014(void *, void *, s32);
void func_0023B08C(void *, void *);
void func_0023B680(void *);
void func_0023BDCC(void *, s32);
void func_0023C860(void *, s32, f32);
void func_0023C87C(void *, s32, f32);
void func_00269820(s32 *);

/* matching device: disable pre-allocation scheduling to retain the loop delay slots. */
void func_0023C6DC(void *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 resource;
    s32 slot;
    s32 count;
    s32 index;
    void *group;
    void *newGroup;

    if (M2C_FIELD(self, u8 *, 0x59) == 0) {
        func_0023B680(self);
    }
    M2C_FIELD(self, s32 *, 0x10) = arg1;
    M2C_FIELD(self, s32 *, 0xC) = 4;
    M2C_FIELD(self, s32 *, 0x14) = arg2;
    M2C_FIELD(self, s32 *, 0x18) = arg3;
    M2C_FIELD(self, s32 *, 0x1C) = arg4;
    index = 0;
    do {
        func_0023C87C(self, index, 0.0f);
        slot = index;
        index += 1;
        func_0023C860(self, slot, 0.0f);
    } while (index < 4);
    group = M2C_FIELD(self, void **, 0x134);
    if (group == NULL) {
        newGroup = _Znwj(0x6C);
        func_0023B014(newGroup, self, arg1);
        M2C_FIELD(self, void **, 0x134) = newGroup;
    } else {
        func_0023AF08(group, (void *)arg1);
    }
    func_0023B08C(M2C_FIELD(self, void **, 0x134), (void *)arg2);
    func_0023B08C(M2C_FIELD(self, void **, 0x134), (void *)arg3);
    func_0023B08C(M2C_FIELD(self, void **, 0x134), (void *)arg4);
    count = M2C_FIELD(M2C_FIELD(self, void **, 0x134), s32 *, 0x68);
    func_0023BDCC(self, count + 1);
    *M2C_FIELD(self, s16 **, 0x124) = (s16) count;
    _ZN8Animator19reservePostureArrayEi(self, count);
    M2C_FIELD(self, f32 *, 0) = 0;
    M2C_FIELD(self, f32 *, 4) = 0;
    M2C_FIELD(self, f32 *, 8) = 0;
    resource = M2C_FIELD(M2C_FIELD(self, void **, 0x138), s32 *, 0x10C);
    if (resource != 0) {
        func_00269820((s32 *)resource);
    }
}
