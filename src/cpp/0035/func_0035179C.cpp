#include "common.h"

extern "C" {
extern char D_006B3C58[];
extern int D_00697CF0;
extern f32 D_00635488;
}

struct Pair { f32 x, y; };

struct B_0035179C {
    void *table;
    const long long key;
    const int serial;
    f32 time; const f32 step;
    int state, count; const int first; const int last; const int index;
    Pair point;
    u8 active;
    int id;
    B_0035179C(int, long long, f32, const Pair *, int, int);
};

B_0035179C::B_0035179C(int i, long long k, f32 t, const Pair *v, int a, int b)
    : key(k), serial(D_00697CF0), time(t), step(D_00635488), state(0), count(0),
      first(a), last(b), index(i), id(0)
{
    table = D_006B3C58;
    point.y = point.x = -1.0f;
    active = 0;
    if (v)
        point = *v;
}
