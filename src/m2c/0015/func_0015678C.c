#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad00[0x24];
    s32 value;
    u8 pad28[4];
    s8 increasing;
} Entry;

typedef struct {
    u8 pad00[0x174];
    s32 state;
    u8 pad178[4];
    u8 page;
} Controller;

s32 *func_001524C0(Controller *, s32);
s32 func_00152250(Controller *, s32);
void func_00362178(Key *);
s32 func_0038AA78(void *, s32);
extern Key D_006CC3B0;
extern Key D_006CC3D0;
extern Key D_006CC3F0;
extern Key D_006CC410;
extern Key D_006CC430;
extern Key D_006CC450;
extern Key D_006CC470;
extern char D_00699D38[];
extern s32 D_0073122C;
extern s32 D_00731230;

void func_0015678C(Controller *self)
{
    char *pad = D_00699D38;
    Key key;
    if (self->page == 0) {
        Entry *entry = (Entry *)func_001524C0(self, 4);
        if (func_0038AA78(pad, 0) == 5) {
            key = D_006CC3B0;
            func_00362178(&key);
            self->page = 1;
        } else if (func_00152250(self, 1) != 0) {
            if (entry->value != 0) {
                key = D_006CC3D0;
                func_00362178(&key);
                entry->increasing = 1;
                entry->value++;
            }
        } else if (func_00152250(self, 0) != 0 && entry->value != 0) {
            key = D_006CC3F0;
            func_00362178(&key);
            entry->increasing = 0;
            entry->value--;
        }
    } else {
        if (func_0038AA78(pad, 0) == 5) {
            key = D_006CC410;
            func_00362178(&key);
            if (D_0073122C == 0)
                self->state = 11;
            else
                self->state = 12;
        } else if (func_0038AA78(pad, 0) == 6) {
            key = D_006CC430;
            func_00362178(&key);
            self->page = 0;
        } else if (func_00152250(self, 1) != 0) {
            if (D_0073122C != 0) {
                key = D_006CC450;
                func_00362178(&key);
                D_00731230 = 1;
                D_0073122C++;
            }
        } else if (func_00152250(self, 0) != 0 && D_0073122C != 0) {
            key = D_006CC470;
            func_00362178(&key);
            D_00731230 = 0;
            D_0073122C--;
        }
    }
}
