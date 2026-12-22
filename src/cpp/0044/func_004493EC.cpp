#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Axis names follow the two vector lanes and paired index fields. */
struct Grid {
#ifdef VERSION_SCPS_15096
    u8 pad[0x17C];
#else
    u8 pad[0x1B8];
#endif
    s32 column, row;
    Vec4 front;
    u8 gap[16];
    Vec4 back;
};

extern "C" s32 func_001044D0(void);
extern "C" s32 func_001C55B4(void **, s32);
extern "C" f32 func_00105A18(s32, s32);

static inline f32 sample(s32 index)
{
    return func_00105A18(func_001C55B4((void **)func_001044D0(), 2) + 0x24, index);
}

typedef int v4si __attribute__((vector_size(16)));

static inline v4si pair(f32 low, f32 high)
{
    v4si result;
    /* matching device: pack the selected coordinate and the zero lane. */
    __asm__("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

extern "C" s128 func_004493EC(Grid *self, u8 forward)
{
    s32 x, z;
    if (forward) {
        x = (s32)self->front[0];
        z = (s32)self->front[2];
    } else {
        x = -(s32)self->back[0];
        z = -(s32)self->back[2];
    }
    f32 a = 0.0f;
    f32 b = 0.0f;

    switch (x) {
    case -1:
        a = sample(self->column + 1);
        break;
    case 1:
        a = sample(self->column);
        break;
    case 0: {
        f32 first = sample(self->column);
        a = (first + sample(self->column + 1)) * 0.5f;
        break;
    }
    }
    switch (z) {
    case -1:
        b = sample(self->row + 1);
        break;
    case 1:
        b = sample(self->row);
        break;
    case 0: {
        f32 first = sample(self->row);
        b = (first + sample(self->row + 1)) * 0.5f;
        break;
    }
    }
    v4si xy = pair(a, 0.0f);
    v4si zw = pair(b, 0.0f);
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}
