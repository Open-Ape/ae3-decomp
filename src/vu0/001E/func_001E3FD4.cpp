#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Owner of the light handles: a vector of handles whose checked access throws. */
struct Owner {
    u8 pad[0xA0];
    s32 *begin, *end;
    u32 size() const { return end - begin; }
    s32 &operator[](u32 i) { return *(begin + i); }
    s32 &at(u32 i);
};
struct State {
    u8 pad[0x18];
    Owner *owner;
};
struct Body {
    u8 pad[0x134];
    f32 height;
};

extern "C" {
extern char D_006DB828[];
void _ZSt20__throw_out_of_rangePKc(const char *);
Body *func_003704E8(s32);
s128 func_001E39C4(Body *);
f32 func_001E39CC(Body *);
}

inline s32 &Owner::at(u32 i)
{
    if (i >= size())
        _ZSt20__throw_out_of_rangePKc(D_006DB828);
    return begin[i];
}

static inline f32 laneX(s128 v)
{
    f32 x;
    /* matching device: take the low word of a packed vector as a float. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 withZ(s128 v, f32 z)
{
    s128 hi;
    /* matching device: put the new Z beside the old high pair, then rotate it into place. */
    __asm__("pextlw %0,%1,%2" : "=r"(hi) : "r"(z), "r"(m2c_ee_pcpyud(v, v)));
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), v);
}

/* The low pair is packed first here, unlike in m2c_ee_vec4_bits. */
static inline s128 packXYZW(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Position of one light with its height, moved back along X by its radius. Zero when it does not exist. */
extern "C" s128 func_001E3FD4(State *self, u32 index)
{
    if (index < self->owner->size()) {
        if (laneX(func_001E39C4(func_003704E8((*self->owner)[index]))) == 0.0f)
            return packXYZW(0.0f, 0.0f, 0.0f, 0.0f);
        s128 position = func_001E39C4(func_003704E8(self->owner->at(index)));
        position = withZ(position, func_003704E8(self->owner->at(index))->height);
        s128 offset = packXYZW(func_001E39CC(func_003704E8(self->owner->at(index))), 0.0f, 0.0f, 0.0f);
        Vec result;
        result = __builtin_mips5900_vsub(15, (Vec)position, (Vec)offset, result);
        return (s128)result;
    }
    return packXYZW(0.0f, 0.0f, 0.0f, 0.0f);
}
