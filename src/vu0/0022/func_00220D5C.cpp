#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Three words read through an index operator. */
struct Triple {
    s32 value[3];
    s32 &operator[](s32 i) { return value[i]; }
};

/* One area of the walk graph. It has up to three neighbours; kind says how the way to a neighbour is measured
   (0 and 2: centre to centre, 1: along the track edge[i]). Names are inferred. */
struct PathEntry {
    u8 visited;
    void *area;
    s32 count;
    Triple neighbour;
    Triple kind;
    Triple edge;
    s32 parent;
    f32 cost;
};

struct PathSearch {
    void **ids;
    s32 length;
    void *group;
    s32 count;
    PathEntry *entries;
};

extern "C" {
f32 func_0021B194(void *);
s128 func_0021B468(void *);
void *func_0021B4E0(void *, s32);
void func_00220D5C(PathSearch *);
}

/* matching device: low word of a vector as a float */
static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 Distance(v4sf a, v4sf b)
{
    v4sf d;
    d = __builtin_mips5900_vsub(15, a, b, d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(GetX(d));
}

/* Shortest ways from entry 0 to every other entry. */
void func_00220D5C(PathSearch *self)
{
    self->entries[0].parent = -1;
    self->entries[0].cost = 0.0f;
    for (;;) {
        f32 cost = 3.4028235e38f;
        s32 nearest = -1;
        s32 i;
        for (i = 0; i < self->count; i++) {
            if (!self->entries[i].visited && self->entries[i].cost < cost) {
                cost = self->entries[i].cost;
                nearest = i;
            }
        }
        if (cost == 3.4028235e38f || nearest == -1) break;

        PathEntry *from = &self->entries[nearest];
        from->visited = 1;
        s128 centre = func_0021B468(from->area);
        for (i = 0; i < from->count; i++) {
            PathEntry *to = &self->entries[from->neighbour[i]];
            if (to->visited) continue;
            switch (from->kind[i]) {
            case 0:
            case 2: {
                s128 other = func_0021B468(to->area);
                cost = Distance((v4sf)centre, (v4sf)other);
                break;
            }
            case 1:
                cost = func_0021B194(func_0021B4E0(from->area, from->edge[i]));
                break;
            }
            cost += from->cost;
            if (cost < to->cost) {
                to->parent = nearest;
                to->cost = cost;
            }
        }
    }
}
