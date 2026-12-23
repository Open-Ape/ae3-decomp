/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Vec4;

/* One lane of a vector: the vector's address and the lane number. */
struct Lane {
    const Vec4 *const v;
    const s32 i;
    Lane(const Vec4 *v_, s32 i_) : v(v_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    v4sf q;
    Vec4(v4sf a) { q = a; }
    Vec4(u128 a) { q = (v4sf)a; }
    Lane operator[](s32 i) const { return Lane(this, i); }
};

/* matching device: move the low word of a quadword to a float register. */
static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

inline Lane::operator f32() const
{
    v4sf t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v->q));
    return GetX(t);
}

static inline v4sf operator-(const Vec4 &a, const Vec4 &b)
{
    return __builtin_mips5900_vsub(15, a.q, b.q, a.q);
}

static inline f32 Length(v4sf d)
{
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(GetX(d));
}

struct Name {
    u8 text[0x20];
};

struct Actor {
    u8 pad[0x30];
    u128 pos; /* 0x30 */
};

extern "C" {
Name Octaword_fromText(const char *);
Actor *entities_find_0020B130(const Name *);
Actor *func_0032D214(void);
s32 func_001083C4(const char *name);
}

/* Whether the player is within 20 units of the named object and more than 5 units higher than it. */
s32 func_001083C4(const char *name)
{
    Name key = Octaword_fromText(name);
    Actor *object = entities_find_0020B130(&key);
    if (object == 0) {
        return 0;
    }
    Actor *player = func_0032D214();
    if (player == 0) {
        return 0;
    }
    f32 distance = Length(Vec4(object->pos) - Vec4(player->pos));
    f32 height = Vec4(player->pos)[1] - Vec4(object->pos)[1];
    bool close = distance < 20.0f;
    bool above = height > 5.0f;
    return close & above;
}
