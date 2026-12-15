#include "common.h"

extern const void *D_006ABA90;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006ABA90) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int func_0018B5E8(void *, int);
typedef int v4si __attribute__((vector_size(16)));

/* lane y of a quad as a float (prot3w + the game's lane read) */
static inline f32 GetY(u128 v)
{
    f32 f;
    v4si t = __builtin_mips5900_prot3w((v4si)v);
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Body {
    u8 pad[0x40];
    u128 pos;
};
extern "C" u128 func_0019DB3C(u128 *, s32, f32);
extern "C" void func_0017EB50(void *, s32, f32, f32, f32, f32);
extern "C" void func_00276DF4(Body *, void *, s32, s32);

extern "C" int func_0019FA98(u8 *p)
{
    static Handler handler;
    u128 tmp = (*(Body **)(p + 0x20))->pos;
    f32 y = GetY(func_0019DB3C(&tmp, 0, 200.0f));
    register f32 py asm("$15"); /* matching device: register pin */
    __asm__("sll %0,%1,0" : "=r"(py) : "r"(__builtin_mips5900_prot3w((v4si)(*(Body **)(p + 0x20))->pos)));
    func_0017EB50(p + 0x54C, 0, py, y, 10.0f, 196.0f);
    *(Handler **)(p + 0x57C) = &handler;
    func_0018B5E8(p + 0x580, 3);
    func_00276DF4(*(Body **)(p + 0x20), (*(Table **)(p + 0x78))->get(2), 0, 0);
    return 0;
}
