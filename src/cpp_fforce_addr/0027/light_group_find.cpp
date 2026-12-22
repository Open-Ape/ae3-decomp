/* matching device: -fforce-addr for the address registers of the loops. */
/* Finds a light of the group by name. The result holds the kind in bits 12-15 and the index below them, or
   -1 when no light has the name. */
#include "common.h"
#include "m2c_ee_packed.h"

/* A 32-character name, compared as two quadwords. */
struct Name {
    s128 lo, hi;
};

static inline s32 Equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inverted = ~(u64)packed;
    s32 result;
    /* matching device: the zero test of the 64-bit result, kept as one instruction. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

inline bool operator==(const Name &a, const Name &b) { return Equal(a.lo, b.lo) && Equal(a.hi, b.hi); }

/* The library's vector, reduced to the members used here. */
template <class P, class T> struct Iterator {
    P current;
    explicit Iterator(const P &p) : current(p) {}
    const P &base() const { return current; }
    T &operator*() const { return *current; }
    Iterator operator+(const s32 &n) const { return Iterator(current + n); }
};
template <class P, class T> static inline s32 operator-(const Iterator<P, T> &a, const Iterator<P, T> &b)
{
    return a.base() - b.base();
}

template <class T> struct Vector {
    typedef Iterator<T *, T> iterator;
    typedef Iterator<const T *, const T> const_iterator;
    void *allocator;
    T *start;
    T *finish;
    T *limit;
    iterator begin() { return iterator(start); }
    const_iterator begin() const { return const_iterator(start); }
    const_iterator end() const { return const_iterator(finish); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 n) { return *(begin() + n); }
};

struct Light {
    void *vtable;
    u8 pad04[0xC];
    Name name;
    s128 color;
    bool disabled;
    u8 pad41[3];
    u32 mask;
    u8 pad48[8];
};
struct DirectionLight : Light { s128 direction; };
struct PointLight : Light { s128 position; };
struct SpotLight : Light { s128 position, direction; };
struct ConeLight : Light { s128 position, direction; f32 inner, outer; };

struct LightGroup {
    Vector<DirectionLight> directions;
    Vector<PointLight> points;
    Vector<SpotLight> spots;
    Vector<Light> ambients;
    Vector<ConeLight> cones;
};

extern "C" s32 func_0027CA48(LightGroup *group, const Name &name)
{
    for (u32 i = 0; i < group->ambients.size(); i++)
        if (group->ambients[i].name == name) return i + 0x1000;
    for (u32 i = 0; i < group->directions.size(); i++)
        if (group->directions[i].name == name) return i + 0x2000;
    for (u32 i = 0; i < group->points.size(); i++)
        if (group->points[i].name == name) return i + 0x3000;
    for (u32 i = 0; i < group->spots.size(); i++)
        if (group->spots[i].name == name) return i + 0x4000;
    for (u32 i = 0; i < group->cones.size(); i++)
        if (group->cones[i].name == name) return i + 0x5000;
    return -1;
}
