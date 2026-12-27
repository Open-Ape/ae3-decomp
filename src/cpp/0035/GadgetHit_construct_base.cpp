#include "common.h"

extern "C" {
extern char GadgetHit_vtable[];
extern int currentPlayer;
extern f32 game_pictureTime;
}

struct Pair { f32 x, y; };

struct GadgetHit {
    void *table;
    const long long key;
    const int serial;
    f32 time; const f32 step;
    int state, count; const int first; const int last; const int index;
    Pair point;
    u8 active;
    int id;
    GadgetHit(int, long long, f32, const Pair *, int, int);
};

GadgetHit::GadgetHit(int i, long long k, f32 t, const Pair *v, int a, int b)
    : key(k), serial(currentPlayer), time(t), step(game_pictureTime), state(0), count(0),
      first(a), last(b), index(i), id(0)
{
    table = GadgetHit_vtable;
    point.y = point.x = -1.0f;
    active = 0;
    if (v)
        point = *v;
}
