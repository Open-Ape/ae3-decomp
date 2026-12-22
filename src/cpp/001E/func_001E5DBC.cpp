#include "m2c_ee_packed.h"

struct Body {
#ifdef VERSION_SCPS_15096
    u8 pad[0xE0];
#else
    u8 pad[0xC0];
#endif
    bool active;
};

/* Iterator over a vector of handles, compared through references as in the C++ library. */
struct Iterator {
    s32 *p;
    Iterator() : p(0) {}
    Iterator(s32 *const &q) : p(q) {}
    s32 &operator*() const { return *p; }
    Iterator &operator++() { ++p; return *this; }
    s32 *const &base() const { return p; }
};
static inline bool operator!=(const Iterator &a, const Iterator &b) { return a.base() != b.base(); }

struct Vector {
    s32 *first, *last, *limit;
    Iterator begin() { return Iterator(first); }
    Iterator end() { return Iterator(last); }
};
struct Owner {
#ifdef VERSION_SCPS_15096
    u8 pad[0xA0];
#else
    u8 pad[0xAC];
#endif
    Vector first;
#ifdef VERSION_SCPS_15096
    u8 padAC[0x114 - 0xAC];
#else
    u8 padB8[0x11C - 0xB8];
#endif
    f32 width;
#ifdef VERSION_SCPS_15096
    u8 pad118[0x174 - 0x118];
#else
    u8 pad120[0x174 - 0x120];
#endif
    bool active;
    u8 pad175[0x250 - 0x175];
    Vector second;
};
struct State {
    u8 pad[0x18];
    Owner *owner;
};

extern "C" {
s32 func_0037052C(s32);
Body *func_003704E8(s32);
void func_001E3518(Body *, u32, s128);
}

/* The low pair is packed first here, unlike in m2c_ee_vec4_bits. */
static inline s128 packXYZW(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Shifts every living entry of both lists to the left by half the width and marks it active. */
extern "C" void func_001E5DBC(State *self)
{
    if (self->owner->active) {
        Iterator i;
        f32 distance = self->owner->width * 0.5f;
        for (i = self->owner->first.begin(); i != self->owner->first.end(); ++i) {
            if ((u8)func_0037052C(*i)) {
                func_003704E8(*i)->active = true;
                s128 offset = packXYZW(-distance, 0.0f, 0.0f, 0.0f);
                func_001E3518(func_003704E8(*i), 0, offset);
            }
        }
        if (self->owner->active) {
            Iterator j;
            for (j = self->owner->second.begin(); j != self->owner->second.end(); ++j) {
                if ((u8)func_0037052C(*j)) {
                    func_003704E8(*j)->active = true;
                    s128 offset = packXYZW(-distance, 0.0f, 0.0f, 0.0f);
                    func_001E3518(func_003704E8(*j), 0, offset);
                }
            }
        }
    }
}
