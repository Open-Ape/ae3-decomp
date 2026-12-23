/* matching device: -fforce-addr schedules the Name copy around the argument loads. */
#include "common.h"
#include "m2c_macros.h"

struct Name {
    s128 a, b;
};

extern "C" {
s32 *func_0025F0CC(void);
s32 func_0025F14C(s32 *, s32);
void func_0025F5DC(void ***, s32);
void func_00276234(void *, s128 *);
void func_00276600(void *, s128);
void func_002767F4(void *);
s32 func_00276B68(void *, const Name &, s32, s32, f32);
f32 func_002773D4(void *, s32, s32);
void func_0030FFD0(void *, s32);
extern f32 D_00635488;
extern Name D_00708650;
extern Name D_00708670;
extern Name D_00708690;
}

typedef float Vec __attribute__((vector_size(16)));

extern "C" s32 func_00578FC8(void *self)
{
    Name name;
    void **clip;
    s128 position;
    f32 elapsed;
    f32 t;
    f32 firstDuration;
    f32 previous;
    s32 handle;
    s32 result;
    void *owner;
    void *actor;

    previous = M2C_FIELD(self, f32 *, 0x30);
    owner = M2C_FIELD(self, void **, 4);
    actor = M2C_FIELD(owner, void **, 0x14);
    if (previous < 0.0f) {
        name = D_00708650;
        handle = func_0025F14C(func_0025F0CC(), (s32)&name);
        name = D_00708670;
        if (func_00276B68(actor, name, 0, 0, 0.0f) != 0) {
            func_002767F4(actor);
        }
        M2C_FIELD(self, f32 *, 0x34) = (f32) (func_002773D4(actor, 0, 0) - D_00635488);
        func_0025F5DC(&clip, handle);
        M2C_FIELD(self, f32 *, 0x38) = (f32) (M2C_FIELD(*clip, f32 (**)(void **), 0x18)(clip) - D_00635488);
        if (clip != NULL) {
            M2C_FIELD(*clip, void (**)(void **), 4)(clip);
        }
        result = 0;
        M2C_FIELD(self, s128 *, 0x10) = (s128) M2C_FIELD(actor, s128 *, 0x40);
        M2C_FIELD(self, f32 *, 0x30) = 0.0f;
        M2C_FIELD(self, s128 *, 0x20) = (s128) M2C_FIELD(M2C_FIELD(self, void **, 8), s128 *, 0x20);
    } else {
        firstDuration = M2C_FIELD(self, f32 *, 0x34);
        elapsed = previous + D_00635488;
        M2C_FIELD(self, f32 *, 0x30) = elapsed;
        if (elapsed < (firstDuration + M2C_FIELD(self, f32 *, 0x38))) {
            if (firstDuration <= elapsed) {
                name = D_00708690;
                if (func_00276B68(actor, name, 0, 0, 0.0f) != 0) {
                    func_002767F4(actor);
                }
                func_002773D4(actor, 0, 0);
            }
            t = M2C_FIELD(self, f32 *, 0x30) / (M2C_FIELD(self, f32 *, 0x34) + M2C_FIELD(self, f32 *, 0x38));
            Vec from = M2C_FIELD(self, Vec *, 0x10);
            Vec to = M2C_FIELD(self, Vec *, 0x20);
            Vec a = __builtin_mips5900_vmulf(15, from, 1.0f - t, from);
            Vec b = __builtin_mips5900_vmulf(15, to, t, to);
            position = (s128)__builtin_mips5900_vadd(15, a, b, a);
            func_00276234(actor, &position);
            Vec end = M2C_FIELD(self, Vec *, 0x20);
            Vec start = M2C_FIELD(self, Vec *, 0x10);
            func_00276600(actor, (s128)__builtin_mips5900_vsub(15, end, start, end));
            result = 0;
        } else {
            func_00276234(actor, (s128 *)((u8 *)self + 0x20));
            func_0030FFD0(owner, 0);
            result = 2;
        }
    }
    return result;
}
