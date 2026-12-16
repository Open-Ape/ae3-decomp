#include "common.h"
#include "m2c_macros.h"

/* The two adjacent words are copied as a single transition record. */
typedef struct { s32 first, second; } State;
extern const State D_0070FF80;
extern f32 D_00635488;

f32 func_00345160(void *);
void func_00345610(void *, f32, f32, f32, f32);
void func_0034869C(void *, f32);
int func_00350988(void);
s32 func_00351218(void *);
f32 func_005A6330(u8 *);
f32 func_005A63B8(void *);
void func_005A6444(void *, void *);
s32 func_005A7490(void *);

s32 func_005A61BC(void *self)
{
    void *player = M2C_FIELD(self, void **, 0x20);
    s32 state = M2C_FIELD(player, s32 *, 0x84C);
    s32 transition;

    if (state != 0) {
        /* matching device: keep the two state tests separate. */
        __asm__("" : "+r"(state));
        if (state != 1) return 0;
    }

    transition = func_00345160(player) >= 0.98f ? 2 : 0;
    if (transition == 0) {
        M2C_FIELD(self, State *, 0x2C) = D_0070FF80;
        return func_00351218(self);
    }

    M2C_FIELD(self, f32 *, 0x38) = func_005A63B8(self);
    M2C_FIELD(self, f32 *, 0x3C) = func_005A6330(self);
    func_005A6444(self, player);
    M2C_FIELD(player, f32 *, 0x898) += D_00635488;
    if ((func_00350988() ^ 3) == 0) {
        func_0034869C((u8 *)player + 0x3D0, 0.03f);
        if (M2C_FIELD(player, u8 *, 0x47E) == 0) {
            func_00345610(player, 0.6108651f, 0.1f, 5.0f, 0.06f);
        }
    } else {
        func_00345610(player, 0.26179934f, 0.15f, 8.0f, 0.06f);
    }
    return func_005A7490(self);
}
