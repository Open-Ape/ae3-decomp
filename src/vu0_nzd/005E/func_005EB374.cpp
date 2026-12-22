/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* The loop of path points and the progress along it. Names are inferred from the arithmetic. */
struct Path {
    u8 pad[0x2C4];
    s128 *begin, *end;
    u8 pad2CC[4];
    s32 nearest;
    f32 distance;
    u8 pad2D8[4];
    f32 progress;

    u32 size() const { return end - begin; }
    s128 &at(u32 i);
    s128 &operator[](u32 i) { return *(begin + i); }
};

extern "C" {
extern const f32 D_00719AA8;
extern char D_00719AA0[];
void _ZSt20__throw_out_of_rangePKc(const char *);
u128 func_0037A948();
f32 func_004748AC(Vec, Vec);
}

inline s128 &Path::at(u32 i)
{
    if (i >= size())
        _ZSt20__throw_out_of_rangePKc(D_00719AA0);
    return begin[i];
}

static inline f32 low(s128 v)
{
    f32 x;
    /* matching device: transfer the low word into a scalar register. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(s128 v) { return low(m2c_ee_prot3w(v)); }
static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return low((s128)d);
}

static inline s128 upper(s128 v) { return m2c_ee_pcpyud(v, 0); }

/* matching device: an empty barrier on the difference keeps the point's upper pair out of the branch delay slot;
   naming the player position here gives it the first saved register. */
static inline f32 hold(f32 x, s128 v)
{
    __asm__("" : "+f"(x) : "r"(v));
    return x;
}

/* Finds the path point nearest to the player and the progress along the segment that starts there. */
extern "C" void func_005EB374(Path *self)
{
    s128 here = (s128)func_0037A948();
    f32 best = D_00719AA8;
    s32 nearest = 0;
    for (u32 i = 0;; ++i) {
        if (i >= self->size()) {
            self->distance = best;
            self->nearest = nearest;
            s128 from = self->at(nearest);
            Vec to = (Vec)self->at((self->nearest + 1) % self->size());
            Vec a = sub((Vec)here, (Vec)from);
            Vec b = sub(to, (Vec)from);
            f32 la = __builtin_sqrtf(dot(a, a));
            f32 lb = __builtin_sqrtf(dot(b, b));
            f32 t = dot(a, b) / (lb * la);
            self->progress = (nearest + t) * 0.2f;
            return;
        }
        s128 p = (*self)[i];
        s128 ph = upper(p);
        if (__builtin_fabsf(hold(low(here) - low(p), here)) > 300.0f)
            continue;
        if (__builtin_fabsf(low(upper(here)) - low(ph)) > 300.0f)
            continue;
        if (__builtin_fabsf(getY(here) - getY(p)) > 50.0f)
            continue;
        Vec d = sub((Vec)p, (Vec)here);
        f32 length = __builtin_sqrtf(func_004748AC(d, d));
        if (length < best) {
            best = length;
            nearest = i;
        }
    }
}
