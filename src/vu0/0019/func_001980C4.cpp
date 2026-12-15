#include "common.h"

extern const void *D_006AB500;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AB500) {}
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
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

struct Model {
    u8 pad[0x20];
    v4sf dir;
};
extern "C" Model *func_00275FF8(void *);

extern "C" int func_001980C4(u8 *p)
{
    static Handler handler;
    f32 k = 0.1f;
    *(f32 *)(p + 0x488) = k;
    *(f32 *)(p + 0x484) = k;
    *(Handler **)(p + 0x498) = &handler;
    *(s32 *)(p + 0x48C) = 40;
    func_0018B5E8(p + 0x49C, 3);
    v4sf d = normalized(func_00275FF8(*(void **)(p + 0x14))->dir);
    v4sf up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    *(v4sf *)(p + 0xA30) = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(d, up), up, d);
    *(bool *)(p + 0xC10) = 0;
    *(f32 *)(p + 0x4D0) = 0.5f;
    return 0;
}
