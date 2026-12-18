#include "common.h"
#include "m2c_macros.h"

s32 func_002A1988(void);
void func_002B3DF0(void *, s32);
void func_0031D05C(void *);
void func_00320E90(void *);
void func_00320F0C(void *);
s32 func_003391EC(void);
s32 func_0034670C(void *);
s32 **func_004F05E8(s32);

void func_0032125C(void *self)
{
    s32 mode;
    s32 active;
    /* matching device: reuse the saved mode register for the lookup result. */
    register s32 found asm("s1");
    void *state;
    /* matching device: keep the updated state in the first argument register. */
    register void *updated asm("a0");

    active = func_002A1988();
    state = func_004F05E8(0);
    if (active) {
        if (M2C_FIELD(state, s32 *, 0x10) == 2) {
            updated = func_004F05E8(0);
            mode = 3;
            goto change;
        }
    } else if (M2C_FIELD(state, s32 *, 0x10) == 3) {
        updated = func_004F05E8(0);
        mode = 2;
change:
        func_002B3DF0(updated, mode);
    }

    if (!active) {
        if (M2C_FIELD(self, f32 *, 0x3A0) >= 0.22f) {
            func_00320E90(self);
            found = 0;
            if (func_003391EC()) {
                void *owner = M2C_FIELD(self, void **, 0x94);
                found = func_0034670C(M2C_FIELD(owner, void **, 0x40));
                found = found != 0;
            }
            if (!(found & 0xFF)) {
                /* matching device: keep the unmasked result live through the branch. */
                __asm__("" : : "r"(found));
                func_0031D05C(self);
            }
        }
        func_00320F0C(self);
        if (M2C_FIELD(self, u8 *, 0x430) && M2C_FIELD(self, s32 *, 0x434) != func_003391EC())
            M2C_FIELD(self, u8 *, 0x430) = 0;
        M2C_FIELD(self, s32 *, 0x434) = func_003391EC();
    }
}
