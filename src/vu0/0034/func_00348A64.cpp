#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Data {
    u8 pad[0x80];
    Name name;
    s128 key;
};

static inline s64 different(s128 a, s128 b)
{
    s64 result;
    /* matching device: reduce the packed equality mask to a one-bit difference. */
    asm("sltu %0,$0,%1" : "=r"(result) : "r"(m2c_ee_ne128(a, b)));
    return result;
}

}

extern "C" {
extern u32 D_00698E48;
extern const char D_00711EC0[];
extern const s128 D_00711EB0;
f32 func_0036F548(void *, f32, f32);
void *func_00165494(void *, s128 *, s128, s128, s128);
void *func_001652F0(u16 *);
void func_00237E84(s128, void *, s32, const char *);

void func_00348A64(s128 pos, s128 dir, Data *data, u8 spawn, u8 play)
{
    if (!data)
        return;
    if (spawn) {
        u32 addr = (u32)data + 0x80;
        if (addr && *(s8 *)&data->name) {
            Handle handle;
            Name name;
            f32 s = func_0036F548(&D_00698E48, 0.48f, 0.6f);
            name = data->name;
            Vec up = (Vec)m2c_ee_vec4_bits(0, 2.0f, 0, 0);
            Vec point = __builtin_mips5900_vadd(15, (Vec)pos, up, up);
            s128 size = m2c_ee_vec4_bits(s, s, s, 0);
            func_00165494(&handle, &name.lo, (s128)point, size, dir);
            ((u8 *)func_001652F0(&handle.id))[1] = 1;
        }
    }
    if (play && different(data->key, D_00711EB0))
        func_00237E84(pos, data, 0, D_00711EC0);
}
}
