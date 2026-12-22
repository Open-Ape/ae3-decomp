#include "common.h"

typedef struct { s128 a, b; } Key;
#define AT(t, o) (*(t *)(self + (o)))

s32 func_003704E8(s32);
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
char *strcpy(char *, const char *);
void func_002A8A74(void *);
void func_003880E4(void *);
s32 func_00617FAC(s32);
extern char D_0071D280[];
extern char D_0071D288[];

void func_0038822C(u8 *self, const char *name) {
    Key keys[2];
    const char *text;
    s32 object;

    func_002A8A74(self + 0x10);
    AT(s32, 0x18) = 0;
    func_003880E4(self);
    strcpy((char *)self + 0x1C, name);
    text = (const char *)func_00617FAC((s32)self);
    func_0035AB88(&keys[1], D_0071D280);
    AT(s32, 0x18) = func_001E8BE8(D_0071D288, text, &keys[1]);
    object = func_003704E8(AT(s32, 0x18));
    func_0035AB88(&keys[1], D_0071D280);
    func_001E48FC(object, &keys[1]);
    func_001E45B8(func_003704E8(AT(s32, 0x18)), 1);
#ifdef VERSION_SCPS_15096
    func_001E7614(func_003704E8(AT(s32, 0x18)), AT(u128, 0));
#else
    func_001E7614(func_003704E8(AT(s32, 0x18)), AT(u128, 0), 0);
#endif
#ifndef VERSION_SCPS_15096
    func_001E611C(func_003704E8(AT(s32, 0x18)));
#endif
}
