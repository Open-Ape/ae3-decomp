#include "common.h"

/* Layout inferred from the event kind, per-frame adjustment and state change. */
struct SettingEvent { u8 pad[0x48]; s32 kind; };
struct SettingState {
    u8 pad[0x104];
    f32 value;
    u8 pad108[0x7C];
    f32 scale;
    u8 pad188[0x368];
    f32 setting;
    s32 state;
};

extern "C" {
extern const char D_0071C090[], D_0071C0B0[], D_0071C0C8[], D_0071C0E0[], D_0071C0F8[], D_0071C118[];
extern f32 D_00635488;
extern s32 D_0064991C;
extern void *D_00699A00;
f32 func_003843F8(void *, const char *);
s32 func_0037A8AC(SettingEvent *);
s32 func_002216C0(SettingEvent *);

void func_006091B4(SettingState *self, SettingEvent *event)
{
    f32 rate = 0.1f;
    self->setting = func_003843F8(D_00699A00, D_0071C090);
    if (func_0037A8AC(event)) {
        if (D_0064991C == 1)
            self->setting = func_003843F8(D_00699A00, D_0071C0B0);
        else if (D_0064991C == 5)
            self->setting = func_003843F8(D_00699A00, D_0071C0E0);
        else
            rate = func_003843F8(D_00699A00, D_0071C0C8);
    } else if (event->kind == 7 && func_002216C0(event)) {
        if (D_0064991C == 2)
            rate = func_003843F8(D_00699A00, D_0071C118);
        else
            rate = func_003843F8(D_00699A00, D_0071C0F8);
    }
    self->state = 3;
    self->value += rate * self->scale / D_00635488;
}
}
