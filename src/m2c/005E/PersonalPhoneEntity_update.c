#include "common.h"
#include "m2c_macros.h"

/* One-byte EE representation of the empty visitor returned by the iterator loop. */
typedef struct { u8 unused; } Fn;
Fn func_005DFC8C(void **first, void **last, Fn visit);
void func_005EFF18(void *);
void func_005F00C4(void *);
void func_005F026C(void *);
void func_005F0FB4(void *);
extern const f32 D_00635488;
extern const f32 D_006999D4;

void PersonalPhoneEntity_update(void *self)
{
    void **target;
    void **last;
    void **first;

    M2C_FIELD(self, s32 *, 0x534)++;
    M2C_FIELD(self, f32 *, 0x520) += D_00635488 * D_006999D4;
    M2C_FIELD(self, f32 *, 0x51C) += D_00635488;
    M2C_FIELD(self, f32 *, 0x4F0) += D_00635488;
    last = M2C_FIELD(self, void ***, 0xE4);
    first = M2C_FIELD(self, void ***, 0xE0);
    func_005DFC8C(first, last, (Fn){0});
    if (M2C_FIELD(self, s32 *, 0x534) >= 4) {
        func_005F00C4(self);
        func_005F026C(self);
        func_005F0FB4(self);
        func_005EFF18(self);
    }
    target = M2C_FIELD(self, void ***, 0x490);
    M2C_FIELD(*target, void (**)(void **), 0xC)(target);
}
