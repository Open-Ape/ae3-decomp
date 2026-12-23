#include "common.h"

typedef long long Pair __attribute__((vector_size(16)));

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    f32 get() const;
    void set(f32 value) const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;

    Lane operator[](s32 i) { return Lane(this, i); }
};

/* A walkable area is a convex polygon; its edges join it to neighbouring areas. */
struct AreaShape { u8 pad00[0x16]; u16 cornerCount; };
struct Area {
    u8 pad00[0x30];
    AreaShape *shape;

    u16 count() const { return shape->cornerCount; }
    static s32 next(s32 i, u16 count) { return i + 1 == count ? 0 : i + 1; }
};

/* start and end are the segment to follow; area and hit receive where it stops. */
struct Path {
    Vec4 start, end;
    Area *area;
    Vec4 hit;
};

extern "C" {
u16 func_0021B3F8(Area *);
Area *func_0021B404(Area *, s32);
u128 func_0021B458(Area *, s32);
s32 func_0021C840(Area *, Vec4 *, Vec4, Vec4, Vec4, Vec4, s32);
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
void func_0021C0E0(Area *, Path *, s32, Area *, bool *);
}

/* matching device: the lane is shifted down with the quadword funnel shift, as in the shared
   lane helpers; the nops are the padding those helpers carry before the shift amount is set. */
__attribute__((always_inline)) inline Lane::operator f32() const
{
    u128 t;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline f32 Lane::get() const { return func_0044BD5C(vector->q, index); }

/* matching device: the index is copied first, which sets the load order around the call. */
inline void Lane::operator=(f32 value) const
{
    s32 i = index;
    vector->q = func_0044BD80(vector->q, i, value);
}

/* The first lane update is expanded in place; the others call the shared copy. */
inline void Lane::set(f32 value) const
{
    u128 old = vector->q;
    Pair mask, word;
    /* matching device: the low-word mask, the value bits and the funnel shift of both. */
    asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    s32 shift = 16 - index * 4;
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)old, mask), word);
}

/* Follows a segment from area to area. enteredEdge is the edge it came in through and goal the
   area that ends the search; reached is set when the segment gets there. */
extern "C" void func_0021C0E0(Area *self, Path *path, s32 enteredEdge, Area *goal, bool *reached)
{
    s32 count;
    /* matching device: this branch is never taken and is removed; it only makes count look
       unset on entry, so the loop tests stay signed. */
    s32 never = enteredEdge & 1;
    never >>= 1;
    if (never) path->area = (Area *)count;

    Vec4 hit, a, b, c, d;
    Vec4 *hitPoint = &hit;

    for (s32 i = 0; i < (count = self->count()); i++) {
        if (i == enteredEdge) continue;
        s32 j = Area::next(i, count);
        a.q = func_0021B458(self, i);
        b.q = func_0021B458(self, j);
        if (!func_0021C840(self, hitPoint, path->start, path->end, a, b, 1)) continue;

        /* The segment leaves through this edge: look for the neighbour that shares it. */
        bool found = false;
        for (s32 n = 0; n < func_0021B3F8(self); n++) {
            Area *other = func_0021B404(self, n);
            if (other == goal) {
                path->area = 0;
                path->hit = path->end;
                if (reached) *reached = true;
                return;
            }
            for (s32 k = 0; k < (count = other->count()); k++) {
                s32 l = Area::next(k, count);
                c.q = func_0021B458(other, k);
                d.q = func_0021B458(other, l);
                if (a[0] == c[0] && a[2] == c[2] && b[0] == d[0] && b[2] == d[2]) found = true;
                else if (a[0] == d[0] && a[2] == d[2] && b[0] == c[0] && b[2] == c[2]) found = true;
                if (found) {
                    func_0021C0E0(other, path, k, goal, reached);
                    return;
                }
            }
        }

        /* No neighbour: stop here and take the height from the edge. The wrap test uses
           enteredEdge itself, not the next index, as the game does. */
        s32 j2 = enteredEdge == self->count() ? 0 : enteredEdge + 1;
        a.q = func_0021B458(self, i);
        b.q = func_0021B458(self, j2);
        path->area = self;
        path->hit = hit;
        c = hit;
        d = hit;
        if (a[1] > b[1]) {
            c[1].set(a[1] + 1.0f);
            d[1] = b[1] - 1.0f;
        } else {
            c[1] = a[1] - 1.0f;
            d[1] = b[1] + 1.0f;
        }
        if (func_0021C840(self, hitPoint, a, b, c, d, 0)) {
            path->hit[1] = hit[1].get();
        } else if (func_0021C840(self, hitPoint, a, b, c, d, 2)) {
            path->hit[1] = hit[1].get();
        }
        return;
    }
    path->area = self;
    path->hit = path->end;
}
