#include "common.h"
#include "m2c_macros.h"

void _ZN8Animator19reservePostureArrayEi(void *, s32);
void *_Znwj(u32);
void func_0023AF08(void *, void *);
void func_0023B014(void *, void *, s32);
void func_0023B08C(void *, void *);
void func_0023B680(void *);
void func_0023BDCC(void *, s32);
void func_0023C860(s16 *, s32, f32);
void func_0023C87C(s16 *, s32, f32);
void func_00269820(s32 *);

void func_0023C41C(void *self, void *first, void *second, f32 weight) {
    s32 count;
    void *group;
    s32 *target;

    if (M2C_FIELD(self, u8 *, 0x59) == 0) {
        func_0023B680(self);
    }
    f32 zero = 0.0f;
    M2C_FIELD(self, s32 *, 0xC) = 2;
    M2C_FIELD(self, void **, 0x10) = first;
    M2C_FIELD(self, void **, 0x14) = second;
    func_0023C87C(self, 0, zero);
    func_0023C87C(self, 1, zero);
    func_0023C860(self, 1, weight);

    group = M2C_FIELD(self, void **, 0x134);
    if (group == NULL) {
        void *created = _Znwj(0x6C);
        func_0023B014(created, self, (s32)first);
        M2C_FIELD(self, void **, 0x134) = created;
    } else {
        func_0023AF08(group, first);
    }
    func_0023B08C(M2C_FIELD(self, void **, 0x134), second);

    count = M2C_FIELD(M2C_FIELD(self, void **, 0x134), s32 *, 0x68);
    func_0023BDCC(self, count + 1);
    *M2C_FIELD(self, s16 **, 0x124) = (s16)count;
    _ZN8Animator19reservePostureArrayEi(self, count);
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 8) = 0;
    target = M2C_FIELD(M2C_FIELD(self, void **, 0x138), s32 **, 0x10C);
    if (target != NULL) {
        func_00269820(target);
    }
}
