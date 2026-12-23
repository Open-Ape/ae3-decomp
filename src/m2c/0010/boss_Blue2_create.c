#include "common.h"

void *_Znwj(u32);
void boss_Blue2_construct(void *, void *);
void func_0027242C(s32, void *);

extern u8 D_006A2F18[];
extern s32 D_00649D60;

typedef struct {
    void *vtable;
} Message;

void boss_Blue2_create(void *owner)
{
    Message m;
    boss_Blue2_construct(_Znwj(0xDE0), owner);
    m.vtable = D_006A2F18;
    func_0027242C(D_00649D60, &m);
}
