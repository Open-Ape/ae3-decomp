/* Inferred contact response. Clip each triangle against six planes,
   then remove the inward velocity and push at each triangle in the resulting fan.
   Names are inferred. */
/* matching device: use the VU0 register file for the plane transforms. */
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: vf0 supplies the homogeneous component. */
register v4sf vz asm("vf0");

static inline f32 GetX(v4sf v)
{
    f32 f;
    /* matching device: extract the low word without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* The uninitialized old value is never read: every lane is written. */
static inline v4sf Add(v4sf a, v4sf b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, a, b, o);
    return o;
}

static inline v4sf Sub(v4sf a, v4sf b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, a, b, o);
    return o;
}

static inline v4sf Scale(v4sf a, f32 f)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, a, f, o);
    return o;
}

#define Distance(plane, p) ({ \
    v4sf _d; _d = __builtin_mips5900_vmul(15, plane, p, _d); \
    _d = __builtin_mips5900_vaddbc(11, _d, _d, 2, _d); \
    _d = __builtin_mips5900_vaddbc(15, _d, _d, 4, _d); \
    _d = __builtin_mips5900_vaddbc(15, _d, plane, 8, _d); \
    GetX(_d); })

static inline v4sf Normalize(v4sf v)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    v4sf o;
    o = __builtin_mips5900_vmulf(15, v, inv, o);
    return o;
}

#define Cross(a, b) __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a)

struct Vec {
    u128 q;
    Vec() {}
    Vec(u128 a) : q(a) {}
    Vec(v4sf a) : q((u128)a) {}
};

struct VecVector;

extern "C" {
void *malloc(size_t);
/* matching device: caller types; the matched definition is "void *malloc_alloc_oom_malloc(s32 bytes)". */
void *malloc_alloc_oom_malloc(size_t) throw();
/* matching device: caller types; the matched definition is "Item *VectorList_copyTo(Item *start, Item *end, Item *out)". */
void VectorList_copyTo(Vec *, Vec *, Vec *, int) throw();
/* matching device: caller types; the matched definition is "void std_destroyPointers_Vector(u8 *a, u8 *b)". */
void std_destroyPointers_Vector(Vec *, Vec *, int) throw();
/* matching device: caller types; the matched definition is "void std_deallocate_Vector(s32 arg0, s32 arg1)". */
void std_deallocate_Vector(Vec *, int) throw();
/* matching device: caller types; the matched definition is "void VectorList_reserve(Buffer *buf, u32 count)". */
void VectorList_reserve(VecVector *, int) throw();
void std_vector_Vector_insertAux(VecVector *, Vec *, const Vec &) throw();
/* matching device: caller types; the matched definition is "void std_vector_Vector_pushBack(vector *v, const _Tp &__x)". */
void std_vector_Vector_pushBack(VecVector *, const Vec &) throw();
/* matching device: caller types; the matched definition is "void swap_VectorPointer(s32 *arg0, s32 *arg1)". */
void swap_VectorPointer(Vec **, Vec **) throw();
Vec *std_copy_Vector(Vec *, Vec *, Vec *, int) throw();
/* matching device: caller types; the matched definition is "void vector_destroyRange_Vector(s32 arg0, s32 arg1)". */
void vector_destroyRange_Vector(Vec *, Vec *, int) throw();
f32 Vector_dot(v4sf, u128) throw();
/* matching device: caller types; the matched definition is "s128 simd_withW(s128 arg0, f32 fparg0)". */
v4sf simd_withW(v4sf, f32) throw();
/* matching device: caller types; the matched definition is "void RigidBody_addForceAt(void *self, Vec vec, Vec target)". */
void RigidBody_addForceAt(void *, v4sf, v4sf) throw();
/* matching device: caller types; the matched definition is "void RigidBody_addTorqueAt(void *arg0, s128 arg1, s128 arg2)". */
void RigidBody_addTorqueAt(void *, v4sf, v4sf) throw();
void _ZdaPv(void *) throw();
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    template <typename _Iter>
    inline __normal_iterator(const __normal_iterator<_Iter> &__i) : _M_current(__i.base()) {}
    Vec &operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    const _Iterator &base() const { return _M_current; }
};

template <typename _IteratorL, typename _IteratorR>
inline bool operator==(const __normal_iterator<_IteratorL> &__lhs, const __normal_iterator<_IteratorR> &__rhs)
{ return __lhs.base() == __rhs.base(); }

template <typename _IteratorL, typename _IteratorR>
inline bool operator!=(const __normal_iterator<_IteratorL> &__lhs, const __normal_iterator<_IteratorR> &__rhs)
{ return __lhs.base() != __rhs.base(); }

template <typename _IteratorL, typename _IteratorR>
inline int operator-(const __normal_iterator<_IteratorL> &__lhs, const __normal_iterator<_IteratorR> &__rhs)
{ return __lhs.base() - __rhs.base(); }

typedef __normal_iterator<Vec *> iterator;
typedef __normal_iterator<const Vec *> const_iterator;

inline void Destroy(iterator first, iterator last)
{
    for (; first != last; ++first) {
    }
}

inline iterator Copy(iterator __first, iterator __last, iterator __result)
{
    for (int __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}

struct VecVector {
    Vec *start, *finish, *eos;
    VecVector() : start(0), finish(0), eos(0) {}
    iterator begin() { return iterator(start); }
    const_iterator begin() const { return const_iterator(start); }
    iterator end() { return iterator(finish); }
    const_iterator end() const { return const_iterator(finish); }
    size_t size() const { return size_t(end() - begin()); }
    bool empty() const { return begin() == end(); }
    Vec &operator[](size_t __n) { return *(begin() + __n); }
    Vec &front() { return *begin(); }
    iterator erase(iterator __first, iterator __last)
    {
        Vec *__i;
        /* matching device: give the copied iterator the lower stack slot. */
        asm("" : "=m"(__i));
        __i = Copy(__last, end(), __first).base();
        Destroy(iterator(__i), end());
        /* matching device: keep that stack slot live across the empty destroy loop. */
        asm("" : : "m"(__i));
        finish = finish - (__last - __first);
        return __first;
    }
};

inline void Swap(Vec *&__a, Vec *&__b)
{
    Vec *__tmp = __a;
    __a = __b;
    __b = __tmp;
}

inline void FreeRange(Vec *__p, s32 __count) { std_deallocate_Vector(__p, __count); }

inline void DestroyVector(VecVector *__v)
{
    Vec *__last = __v->finish;
    for (Vec *__p = __v->start; __p != __last; ++__p) {
    }
    FreeRange(__v->start, __v->eos - __v->start);
}

struct Contacts {
    u128 *ptr;
    s32 count;
};

extern "C" void NearWalls_construct(Contacts *, v4sf, void *, s32, s32, f32) throw();

struct Body {
    u8 pad0[0x7C0];
    u8 rigid[0x10];
    v4sf pos;          /* 0x7D0 */
    u8 pad1[0x80];
    v4sf vel;          /* 0x860 */
    u8 pad2[0x70];
    v4sf m[4];         /* 0x8E0 */
    v4sf planes[6];    /* 0x920 */
};

struct Plane {
    v4sf v;
    Plane() {}
};

extern "C" void VehicleEntity_boat_collide(Body *self)
{
    Contacts c;
    NearWalls_construct(&c, self->pos, self, 6, 0, 20.0f);
    s32 n = c.count;
    Plane planes[6];
    for (s32 i = 0; i < 6; i++) {
        v4sf t;
        v4sf src = self->planes[i];
        v4sf a;
        a = __builtin_mips5900_vmulbc(7, self->m[0], src, 1, a);
        a = __builtin_mips5900_vmaddbc(7, a, self->m[1], src, 2, a);
        t = __builtin_mips5900_vmaddbc(7, a, self->m[2], src, 4, t);
        v4sf s = __builtin_mips5900_vmul(15, t, self->m[3], self->m[3]);
        a = __builtin_mips5900_vmulbc(8, vz, s, 1, a);
        a = __builtin_mips5900_vmaddbc(8, a, vz, s, 2, a);
        s = __builtin_mips5900_vmaddbc(8, a, vz, s, 4, s);
        t = __builtin_mips5900_vsub(8, src, s, t);
        *(u128 *)&planes[i].v = (u128)t;
    }
    s32 k = 0;
    if (k < n) {
        s32 bytes = 0;
        s32 idx = 0;
        do {
            VecVector poly;
            /* matching device: preserve the gap between the two vector objects. */
            s32 unused[4];
            VecVector out;
            {
                s32 old = poly.finish - poly.start;
                Vec *first = poly.start;
                Vec *last = poly.finish;
                Vec *tmp = (Vec *)malloc(0xA0);
                if (tmp == 0)
                    tmp = (Vec *)malloc_alloc_oom_malloc(0xA0);
                VectorList_copyTo(first, last, tmp, 0);
                std_destroyPointers_Vector(poly.start, poly.finish, 0);
                std_deallocate_Vector(poly.start, poly.eos - poly.start);
                poly.start = tmp;
                poly.finish = tmp + old;
                poly.eos = poly.start + 10;
            }
            VectorList_reserve(&out, 10);
            {
                /* Integer addressing keeps the record offset as the first operand. */
                const Vec &x = Vec(*(u128 *)(bytes + (s32)c.ptr));
                if (poly.finish != poly.eos) {
                    Vec *end = poly.finish;
                    if (end)
                        new (end) Vec(x);
                    poly.finish = end + 1;
                } else
                    std_vector_Vector_insertAux(&poly, poly.finish, x);
            }
            {
                s32 index = idx + 1;
                /* matching device: keep this index out of strength reduction. */
                asm("" : "+r"(index));
                std_vector_Vector_pushBack(&poly, Vec(c.ptr[index]));
            }
            {
                s32 index = idx + 2;
                /* matching device: keep this index out of strength reduction. */
                asm("" : "+r"(index));
                std_vector_Vector_pushBack(&poly, Vec(c.ptr[index]));
            }
            std_vector_Vector_pushBack(&poly, Vec(c.ptr[idx]));
            for (s32 p = 0; p < 6; p++) {
                for (s32 j = 0; j < (int)poly.size() - 1; j++) {
                    f32 da = Distance(planes[p].v, ((v4sf)poly[j].q));
                    f32 db = Distance(planes[p].v, ((v4sf)poly[j + 1].q));
                    if (da < 0.0f) {
                        std_vector_Vector_pushBack(&out, poly[j]);
                        if (0.0f < db)
                            std_vector_Vector_pushBack(&out, Vec(Add(((v4sf)poly[j].q), Scale(Sub(((v4sf)poly[j + 1].q), ((v4sf)poly[j].q)), -da / (db - da)))));
                    } else if (db < 0.0f) {
                        std_vector_Vector_pushBack(&out, Vec(Add(((v4sf)poly[j].q), Scale(Sub(((v4sf)poly[j + 1].q), ((v4sf)poly[j].q)), da / (da - db)))));
                    }
                }
                if (out.empty()) {
                    poly.erase(poly.begin(), poly.end());
                    break;
                }
                std_vector_Vector_pushBack(&out, out.front());
                Swap(poly.start, out.start);
                Swap(poly.finish, out.finish);
                swap_VectorPointer(&poly.eos, &out.eos);
                {
                    iterator first = out.begin();
                    iterator last = out.end();
                    iterator e(std_copy_Vector(last.base(), out.finish, first.base(), 0));
                    vector_destroyRange_Vector(e.base(), out.end().base(), 0);
                    out.finish = out.finish - (last - first);
                }
            }
            for (s32 i = 1; i < (int)poly.size() - 1; i++) {
                u128 p0 = poly.start[0].q;
                s32 next = i + 1;
                const Vec &a = poly[i];
                const Vec &b = poly[next];
                v4sf edge1 = Sub((v4sf)b.q, (v4sf)p0);
                v4sf edge0 = Sub((v4sf)a.q, (v4sf)p0);
                v4sf nrm = Normalize(Cross(edge1, edge0));
                v4sf plane = simd_withW(nrm, -Vector_dot(nrm, p0));
                /* matching device: fixed registers for the velocity and its projection on the plane. */
                register v4sf vel asm("vf4") = self->vel;
                register v4sf p asm("vf1");
                p = __builtin_mips5900_vmul(15, vel, plane, p);
                p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
                p = __builtin_mips5900_vaddbc(15, p, p, 4, p);
                v4sf push = Scale(plane, 300.0f);
                f32 d = GetX(p);
                f32 zero = 0.0f;
                /* matching device: finish the push vector before the comparison with zero. */
                asm("" : "+f"(zero) : "j"(push));
                if (d < zero) {
                    /* matching device: the projection is written out again; the compiler merges both. */
                    v4sf t;
                    t = __builtin_mips5900_vmul(15, vel, plane, t);
                    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
                    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
                    self->vel = Sub(vel, Scale(plane, GetX(t)));
                    /* matching device: treat the plane as changed so the second scale is computed again. */
                    asm("" : "+j"(plane));
                }
                Vec *second = &poly[i], *third = &poly[next];
                v4sf middle = Scale(Add(Add((v4sf)poly.start[0].q, (v4sf)second->q), (v4sf)third->q), 0.33333331f);
                RigidBody_addForceAt(self->rigid, push, middle);
                RigidBody_addTorqueAt(self->rigid, Scale(plane, 300.0f), middle);
            }
            std_destroyPointers_Vector(out.start, out.finish, 0);
            std_deallocate_Vector(out.start, out.eos - out.start);
            DestroyVector(&poly);
            idx += 5;
            k++;
            bytes += 80;
        } while (k < n);
    }
    if (c.ptr != 0)
        _ZdaPv(c.ptr);
}
