#include "common.h"
#include "screen_layout.h"

typedef struct { s128 a, b; } Key;
#define AT(t, o) (*(t *)(self + (o)))

extern "C" {
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001E45B8(s32, int);
void func_001E611C(s32);
void func_001E48FC(s32, Key *);
void Octaword_fromText(Key *, const char *);
s32 func_001E8BE8(const char *, const char *, const Key *);
char *strncpy(char *, const char *, unsigned);
extern char D_0071D280[];

void func_00387FA0(u8 *self, const char *group, const char *text) {
    Key keys[2];
    s32 object;
    if (!(func_0037052C(AT(s32, 0x18)) & 0xFF)) {
        Octaword_fromText(&keys[1], D_0071D280);
        AT(s32, 0x18) = func_001E8BE8(group, text, &keys[1]);
        object = func_003704E8(AT(s32, 0x18));
        Octaword_fromText(&keys[1], D_0071D280);
        func_001E48FC(object, &keys[1]);
        PLACE_LABEL(func_003704E8(AT(s32, 0x18)), m2c_ee_vec4_bits(42, 300, 1, 1));
        func_001E45B8(func_003704E8(AT(s32, 0x18)), 1);
#ifndef VERSION_SCPS_15096
        func_001E611C(func_003704E8(AT(s32, 0x18)));
#endif
    } else {
        strncpy((char *)self + AT(s32,0x9C)*64 + 0x5C, group, 32);
        strncpy((char *)self + AT(s32,0x9C)*64 + 0x7C, text, 32);
        AT(s32,0x9C)++;
    }
}
}
