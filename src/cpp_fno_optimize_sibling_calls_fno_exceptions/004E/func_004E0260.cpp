/* matching device: -fno-exceptions for instruction scheduling and register allocation. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetW(u128 v, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"((v4si)v)); /* matching device: asm helper */
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

struct Pos_004E0260 {
    u8 pad0[0x30];
    u128 pos;
};

extern "C" {
void ***func_00281870();
s32 func_00281994(void *);
void func_00281168(void *);
s32 func_00221644();
void func_00281180(void *, u128);
s32 func_0020BA94();
void func_00281198(void *);
void func_00281230(void *);
void func_002812C8(void *);
}

extern "C" void func_004E0260()
{
    void *r = (void *)func_00281994(func_00281870());
    func_00281168(r);
    func_00281180(r, ((Pos_004E0260 *)func_00221644())->pos);
    Pos_004E0260 *c = (Pos_004E0260 *)func_0020BA94();
    if (c != 0) {
        func_00281180(r, SetW(c->pos, 1.0f));
    }
    func_00281198(r);
    func_00281230(r);
    func_002812C8((void *)func_00281994(func_00281870()));
}
