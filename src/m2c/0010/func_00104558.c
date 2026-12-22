#include "common.h"

void *_Znwj(u32);
void func_00442BA4(void *, void *);
void func_0027242C(s32, void *);

extern u8 D_006A2F18[];
extern s32 D_00649D60;

typedef struct {
    void *vtable;
} Message;

void func_00104558(void *owner)
{
    Message m;
    func_00442BA4(_Znwj(0xDE0), owner);
    m.vtable = D_006A2F18;
    func_0027242C(D_00649D60, &m);
}
