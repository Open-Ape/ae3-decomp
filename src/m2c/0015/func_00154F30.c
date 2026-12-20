#include "common.h"

/* Two menu pages share a selection and a 32-byte key for each command. */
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

Entry *func_001524C0(Controller *, s32);
s32 func_00152250(Controller *, s32);
s32 func_00362178(const Key *);
s32 func_0038AA78(void *, s32);
typedef struct {
    u8 pad[0x64];
    s16 entries[4];
} Table;

s32 func_0012FB3C(void *);
extern void *D_006A5AAC;
extern Key D_006CC0C0;
extern Key D_006CC0E0;
extern Key D_006CC100;
extern Key D_006CC120;
extern Key D_006CC140;
extern Key D_006CC160;
extern Key D_006CC180;
extern Key D_006CC1A0;
extern Key D_006CC1C0;
extern Key D_006CC1E0;
extern Key D_006CC200;
extern Key D_006CC220;
extern char D_00699D38[];
extern s32 D_00731224;
extern s32 D_00731228;

void func_00154F30(Controller *self)
{
    char *pad = D_00699D38;
    Key key;
    Entry *entry = func_001524C0(self, 2);
    if (self->page == 0) {
        if (func_0038AA78(pad, 0) == 5) {
            void *source = D_006A5AAC;
            self->page = 1;
            Table *table = (Table *)func_0012FB3C(source);
            if (table->entries[entry->value] == -1)
                D_00731224 = 0;
            else
                D_00731224 = 1;
            key = D_006CC0C0;
            func_00362178(&key);
        } else if (func_00152250(self, 1) != 0) {
            if (entry->value != 3) {
                key = D_006CC0E0;
                func_00362178(&key);
                entry->increasing = 1;
                entry->value++;
            }
        } else if (func_00152250(self, 0) != 0 && entry->value != 0) {
            key = D_006CC100;
            func_00362178(&key);
            entry->increasing = 0;
            entry->value--;
        }
    } else {
        if (func_0038AA78(pad, 0) == 5) {
            Table *table = (Table *)func_0012FB3C(D_006A5AAC);
            switch (D_00731224) {
            case 0:
                if (table->entries[entry->value] == -1) {
                    self->state = 8;
                    key = D_006CC120;
                    func_00362178(&key);
                } else {
                    key = D_006CC140;
                    func_00362178(&key);
                }
                break;
            case 1:
                if (table->entries[entry->value] != -1) {
                    self->state = 7;
                    key = D_006CC160;
                    func_00362178(&key);
                } else {
                    key = D_006CC180;
                    func_00362178(&key);
                }
                break;
            case 2:
                if (table->entries[entry->value] != -1) {
                    self->state = 9;
                    key = D_006CC1A0;
                    func_00362178(&key);
                } else {
                    key = D_006CC1C0;
                    func_00362178(&key);
                }
                break;
            }
        } else if (func_0038AA78(pad, 0) == 6) {
            key = D_006CC1E0;
            func_00362178(&key);
            self->page = 0;
        } else if (func_00152250(self, 1) != 0) {
            if (D_00731224 != 2) {
                key = D_006CC200;
                func_00362178(&key);
                D_00731228 = 1;
                D_00731224++;
            }
        } else if (func_00152250(self, 0) != 0 && D_00731224 != 0) {
            key = D_006CC220;
            func_00362178(&key);
            D_00731228 = 0;
            D_00731224--;
        }
    }
}
