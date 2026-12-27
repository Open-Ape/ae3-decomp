/* matching device: -mvu0-use-vf1-vf31 for the vector moves and -fforce-addr for the address registers. */
/* Empties the volume set and fills it again: one volume over the whole level, or a grid of ten by ten boxes in
   one of two sizes. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the identity row (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
};

/* matching device: the rows have different vector types, which gives the retail order of the row stores. */
struct Matrix {
    u128 x;
    v4si y;
    u128 z;
    v4sf w;

    Matrix() throw();
    Matrix(u128 a, v4si b, u128 c, v4sf d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct Name {
    u128 lo, hi;
    Name(const char *text);
};

struct Entry;

struct Pool {
    s32 word[4];
};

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

struct Entries {
    typedef Iterator<Entry **, Entry *> iterator;
    typedef Iterator<Entry *const *, Entry *const> const_iterator;
    Entry **start, **finish, **limit;
    iterator begin() { return iterator(start); }
    iterator end() { return iterator(finish); }
    const_iterator begin() const { return const_iterator(start); }
    const_iterator end() const { return const_iterator(finish); }
    u32 size() const { return u32(end() - begin()); }
    Entry *&operator[](u32 n) { return *(begin() + n); }
};
typedef Iterator<void **, void *> NameIter;
struct Names {
    void **start, **finish, **limit;
    NameIter begin() { return NameIter(start); }
    NameIter end() { return NameIter(finish); }
};

struct Set;
extern "C" {
void MemoryPool_free(Pool *, Entry *);
void vector_erase_ZonePoint(Names *, NameIter, NameIter);
void vector_erase_SceneZone(Entries *, Entries::iterator, Entries::iterator);
void SceneZones_numberAndLink(Set *);
s32 SceneZonesImpl_add(struct Owner *, const Name &, const Matrix &, Vec4);
void Octaword_fromText(Name *, const char *);
}
inline Name::Name(const char *text) { Octaword_fromText(this, text); }

struct Owner {
    Names names;
    Entries entries;
    Pool pool;
    void clear()
    {
        for (u32 i = 0; i < entries.size(); i++)
            MemoryPool_free(&pool, entries[i]);
        vector_erase_ZonePoint(&names, names.begin(), names.end());
        vector_erase_SceneZone(&entries, entries.begin(), entries.end());
    }
};
struct Set {
    Owner *owner;
};

/* matching device: the scratch matrix is a default argument, so it stays alive until the caller's call ends.
   The axis variable is reused for the Z row. */
static inline Matrix Identity(Matrix m = Matrix())
{
    v2di zero = (v2di)(u128)0;
    u128 axis = (u128)unit;
    v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)axis));
    v2di y = __builtin_mips5900_pcpyud(w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    axis = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.w = (v4sf)w;
    m.y = (v4si)y;
    m.x = x;
    m.z = axis;
    return Matrix(m.x, m.y, m.z, m.w);
}

static inline Matrix Translate(Vec4 t, Matrix m = Matrix())
{
    v2di zero = (v2di)(u128)0;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t.q, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    u128 axis = (u128)unit;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)axis));
    v2di y = __builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    axis = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.w = w;
    m.y = (v4si)y;
    m.x = x;
    m.z = axis;
    return Matrix(m.x, m.y, m.z, m.w);
}

extern "C" void SceneZones_makeTestZones(Set *self, s32 mode)
{
    self->owner->clear();
    switch (mode) {
    case 0:
        SceneZonesImpl_add(self->owner, Name("all"), Identity(), Vec4(4000.0f, 4000.0f, 4000.0f, 1.0f));
        break;
    case 1:
        for (s32 i = 0; i < 10; i++)
            for (s32 j = 0; j < 10; j++) {
                Vec4 position((i - 5) * 400.0f, 0.0f, (j - 5) * 400.0f, 1.0f);
                SceneZonesImpl_add(self->owner, Name("type_1"), Translate(position), Vec4(260.0f, 260.0f, 260.0f, 1.0f));
            }
        break;
    case 2:
        for (s32 i = 0; i < 10; i++)
            for (s32 j = 0; j < 10; j++) {
                Vec4 position((i - 5) * 100.0f, 0.0f, (j - 5) * 100.0f, 1.0f);
                SceneZonesImpl_add(self->owner, Name("type_1"), Translate(position), Vec4(60.0f, 260.0f, 60.0f, 1.0f));
            }
        break;
    }
    SceneZones_numberAndLink(self);
}
