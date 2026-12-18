/* The two 32-byte blocks are inferred to be names from their use in the lookup and dispatch. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 first, second; } Name;
typedef struct Mat276 Mat276;

extern s32 *func_0016563C(s32 *, s128 *, s32 *);
extern s32 func_001B35E4(void *, s128, f32);
extern Mat276 *func_00275FF8(void *);
extern void func_0027651C(void *, s32);
extern void func_00276DF4(void *, s32, u32, s32);
extern Name D_006D63C0;
extern Name D_007353E0;

void func_001BAED8(s32 arg0, s32 arg1, void *self)
{
    s32 handle[4];
    Name first, second;
    void *actor = M2C_FIELD(self, void **, 0x9D0);
    first = D_007353E0;
    func_0016563C(handle, &first.first, (s32 *)func_00275FF8(actor));

    f32 scale = 1.0f;
    /* matching device: prepare the scale with the address of the second name. */
    __asm__("" : "+f"(scale) : "r"(&second));
    s128 position = M2C_FIELD(actor, s128 *, 0x40);
    second = D_006D63C0;
    func_001B35E4(&second, position, scale);
    if (!M2C_FIELD(self, s32 *, 0xD74)) {
        void *table = M2C_FIELD(self, void **, 0x70);
        s32 limit = 2;
        s32 value;
        if (limit < M2C_FIELD(table, s32 *, 0x3C))
            value = M2C_FIELD(M2C_FIELD(table, void **, 0x38), s32 *, 8);
        else
            value = 0;
        func_00276DF4(actor, value, 0, 0);
        func_0027651C(actor, 0);
        actor = M2C_FIELD(self, void **, 0xF68);
        if (actor != NULL)
            func_0027651C(actor, 0);
    }
}
