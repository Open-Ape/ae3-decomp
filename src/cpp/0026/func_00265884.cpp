#include "common.h"

struct Mgr_00265884 {
    u8 pad[0x20];
    s32 *arr;
};
extern Mgr_00265884 *D_006496D8;

struct C_006AF570 {
    virtual void f0();
    s32 value;
    C_006AF570(s32 v) : value(v) {}
};

static inline s32 Get_00265884(s32 i)
{
    s32 *arr = D_006496D8->arr;
    arr += i;
    return *arr;
}

extern "C" C_006AF570 *func_00265884(s32 i)
{
    C_006AF570 *o = new C_006AF570(Get_00265884(i));
    __asm__ volatile("" : : : "memory"); /* matching device: barrier */
    return o;
}
