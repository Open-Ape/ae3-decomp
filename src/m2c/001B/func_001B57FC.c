#include "common.h"

typedef struct { s128 a, b; } Key;
extern s32 D_0063F570;
extern s32 D_006ACEF0;
extern Key D_006D5A50;
extern s8 D_007359A0;
extern s32 *D_007359A8;

int func_00182FC8(void *, int);
int func_0018B5E8(void *, int);
s32 func_001B35E4(void *, s128, f32);
s32 func_001BA0AC(void *);
u8 func_00207F84(void);
void func_0020B76C(void *, void *);
void func_00239624(s32 *);
void **func_0032161C(void);
int func_003216BC(void);

s32 func_001B57FC(u8 *self)
{
    Key key;
    s32 value;
    u8 *list;
    u8 *state;
    s32 limit;

    if (!D_007359A0) {
        D_007359A8 = &D_006ACEF0;
        D_007359A0 = 1;
    }
    limit = 5;
    if (!func_00207F84() && func_0032161C())
        func_0020B76C((void *)func_003216BC(), &D_0063F570);
    list = *(u8 **)(self + 0x70);
    state = self + 0x4F0;
    if (*(s32 *)(list + 0x3C) > limit)
        value = *(s32 *)(*(u8 **)(list + 0x38) + 0x14);
    else
        value = 0;
    *(s32 *)(state + 0x24) = 0;
    *(_Bool *)(state + 0x28) = 0;
    *(s32 *)(state + 0x20) = value;
    state[0x2A] = 1;
    *(s32 ***)(self + 0x524) = &D_007359A8;

    func_0018B5E8(self + 0x530, 3);
    s128 pos = *(s128 *)(*(u8 **)(self + 0x28) + 0x40);
    key = D_006D5A50;
    func_001B35E4(&key, pos, 1.0f);
    func_001BA0AC(self + 0xFD8);
    func_00239624((s32 *)(self + 0x810));
    func_00239624((s32 *)(self + 0x8E0));
    func_00182FC8(self + 0xEF0, 4);
    return 0;
}
