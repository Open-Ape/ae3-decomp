#include "common.h"

inline void *operator new(unsigned, void *p) throw() { return p; }

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: pack the new W lane before rotating the upper pair. */
static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

/* matching device: align the two trailing quadwords for the inline copy.
   Only time is assigned. The other bytes are copied as opaque storage. */
struct __attribute__((aligned(16))) Tail {
    u8 reserved[16];
    f32 time;
    u8 padding[12];
};

struct Point {
    u128 pos;
    Tail tail;
    Point() {}
    Point(const Point &o) : pos(o.pos)
    {
        __builtin_memcpy(&tail, &o.tail, sizeof(tail));
    }
};

/* List layout inferred from the end test and the 48-byte advance. */
struct PointList;

extern "C" void func_005B2D54(PointList *, Point *, const Point &);

struct PointList {
    Point *start;
    Point *finish;
    Point *end;

    void push_back(const Point &p)
    {
        Point *f = finish;
        if (f != end) {
            if (f != 0)
                new (f) Point(p);
            finish = f + 1;
        } else {
            func_005B2D54(this, finish, p);
        }
    }
};

struct Track {
    PointList *points;
};

extern "C" void func_003547F0(Track *t, v4si pos, f32 time)
{
    Point p;

    PointList *list = t->points;
    v4si vec = SetW(pos, 1.0f);
    p.pos = (u128)vec;
    p.tail.time = time;
    list->push_back(p);
}
