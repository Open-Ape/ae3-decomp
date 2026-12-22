#include "common.h"

typedef struct { s128 a, b; } Key;
#define AT(t, o) (*(t *)(self + (o)))

s32 func_003704E8(s32);
void func_001F0268(s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, u128);
#else
void func_001E7614(s32, u128, u8);
#endif
void func_001E45B8(s32, int);
void func_001E611C(s32);
void func_001E48FC(s32, Key *);
void func_0035AB88(Key *, const char *);
s32 func_001E8BE8(const char *, const char *, const Key *);
void func_002A9174(void *);
void func_002A8C18(void *);
void func_002A8D84(void *);
void func_00367960(void **);
s32 func_001E497C(s32);
extern void **D_006981A8;
extern char D_0071D280[];

void func_00388424(u8 *self) {
    Key keys[2];
    s32 object;
    char *entry;

    if (AT(u8, 0xA0)) {
        if (AT(s32, 0xA4)-- < 0)
            AT(u8, 0xA1) = 1;
    } else if (!AT(u8, 0xA1)) {
        func_002A9174(self + 0x10);
        func_002A8C18(self + 0x10);
        func_00367960(D_006981A8);
        if (func_001E497C(func_003704E8(AT(s32, 0x18)))) {
            if (AT(s32, 0x9C) > 0) {
                func_001F0268(func_003704E8(AT(s32, 0x18)));
                AT(s32, 0x9C)--;
                func_0035AB88(&keys[1], D_0071D280);
                entry = (char *)self + AT(s32, 0x9C) * 64;
                AT(s32, 0x18) = func_001E8BE8(entry + 0x5C, entry + 0x7C, &keys[1]);
                object = func_003704E8(AT(s32, 0x18));
                func_0035AB88(&keys[1], D_0071D280);
                func_001E48FC(object, &keys[1]);
#ifdef VERSION_SCPS_15096
                func_001E7614(func_003704E8(AT(s32, 0x18)), AT(u128, 0));
#else
                func_001E7614(func_003704E8(AT(s32, 0x18)), AT(u128, 0), 0);
#endif
                func_001E45B8(func_003704E8(AT(s32, 0x18)), 1);
#ifndef VERSION_SCPS_15096
                func_001E611C(func_003704E8(AT(s32, 0x18)));
#endif
            } else {
                func_001F0268(func_003704E8(AT(s32, 0x18)));
                func_002A8D84(self + 0x10);
                AT(u8, 0xA0) = 1;
                AT(s32, 0xA4) = 10;
            }
        }
    }
}
