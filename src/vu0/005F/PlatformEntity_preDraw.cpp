/* matching device: -mvu0-use-vf1-vf31 for the distance and matrix calculations. */
#include "game/entity/PlatformEntity.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
/* A matrix. */
union Rows { s128 row[4]; Vec v[4]; };
struct Iterator { Rows *cur, *first, *last, **node; };
/* A deque block has eight 64-byte matrices. */
struct History {
    void *map;
    u32 capacity;
    Iterator begin, end;
    static inline u32 count(const Iterator &end, const Iterator &begin) {
        s32 blocks = ((s32)((u8 *)end.node - (u8 *)begin.node) >> 2) - 1;
        return blocks * 8 + (end.cur - end.first) + (begin.last - begin.cur);
    }
    u32 size() const { return count(end, begin); }
};
struct Model { u8 pad[0x30]; u8 active; };
extern const char D_0071AC98[];
extern "C" {
void func_005F7528(PlatformEntity *);
void func_005F6940(History *, const Rows *);
void _ZSt19__throw_range_errorPKc(const char *);
Iterator func_005F6DA0(const Iterator *, s32);
s32 func_00267F8C(Model *, const Rows *);
void func_005F69A0(History *);
Vec func_0037A948();
f32 func_004748AC(Vec, Vec);
void *func_002689F8(Model *);
s32 func_00285C44(void *, PlatformEntity *, s32, s32);
s32 isDebugDisplayOn();
void func_00285C7C(void *, s32);
void *func_00268A50(Model *);
s32 func_002460A0(void *, PlatformEntity *);
void func_00384EF8(void *, Rows *, PlatformEntity *);
void func_00441F40(Rows *);
void func_00377EF8(void *, Rows *);
void func_00377E78(void *);
void func_00383024(void *);
Vec func_0044BD3C(f32, f32, f32, f32);

static inline f32 distance(PlatformEntity *p)
{
    Vec eye = func_0037A948();
    Vec d = __builtin_mips5900_vsub(15, eye, p->position, eye);
    return __builtin_sqrtf(func_004748AC(d, d));
}

static inline void scale(Rows &copy, Rows &m, Vec s)
{
    Vec z = __builtin_mips5900_vsub(11, s, s, s);
    Vec x = __builtin_mips5900_vsub(14, s, s, s);
    s = __builtin_mips5900_vsub(13, s, s, s);
    copy.v[3] = unit;
    m.v[1] = s;
    m.v[0] = x;
    m.v[2] = z;
    m.v[3] = unit;
    copy.v[0] = x;
    copy.v[1] = s;
    copy.v[2] = z;
}

static inline void translate(Rows &copy, Rows &m, s128 pos)
{
    func_00441F40(&m);
    /* matching device: read the basis in t5 before the masked moves.
       XYZ and W are both overwritten before any lane is consumed. */
    register u128 basis asm("t5") = (u128)unit;
    Vec w;
    __asm__("" : "=j"(w) : "r"(basis));
    w = __builtin_mips5900_vmove(7, (Vec)pos, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(s128)0;
    Pair row = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair y = __builtin_mips5900_pcpyud(row, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.v[3] = w;
    m.row[1] = (s128)y;
    m.row[0] = (s128)x;
    m.row[2] = (s128)z;
    copy.row[0] = (s128)x;
    copy.row[1] = (s128)y;
    copy.row[2] = (s128)z;
    copy.v[3] = w;
}

static inline bool near(PlatformEntity *p) { return distance(p) < p->nearDistance; }

void PlatformEntity_preDraw(PlatformEntity *p)
{
    Rows current, scratch;
    if (!p->frames)
        func_005F7528(p);
    ++p->frames;
    bool show = p->updates > 0 && p->frames > 0;
    if (show) {
        s128 x = ((Rows *)p->local)->row[0], y = ((Rows *)p->local)->row[1], z = ((Rows *)p->local)->row[2], w = ((Rows *)p->local)->row[3];
        current.row[0] = x;
        current.row[1] = y;
        current.row[2] = z;
        current.row[3] = w;
    } else {
        func_00441F40(&scratch);
        scale(current, scratch, func_0044BD3C(0, 0, 0, 0));
    }
    History &queue = (History &)p->history;
    func_005F6940(&queue, &current);
    /* matching device: keep the upper bound in s3 across the range check. */
    register u32 index asm("s3") = 1;
    __asm__("" : "+r"(index));
    u32 size = queue.size();
    if (size - 1 <= index)
        index = size - 1;
    if (index >= size)
        _ZSt19__throw_range_errorPKc(D_0071AC98);
    func_00267F8C((Model *)p->model, func_005F6DA0(&queue.begin, index).cur);
    ((Model *)p->model)->active = show & p->visible;
    if (queue.size() > 8)
        func_005F69A0(&queue);
    if (!p->settings.nearOnly || distance(p) < 300.0f) {
        if (p->f5BC)
            func_00285C44(func_002689F8((Model *)p->model), p, -1, 0);
        if (isDebugDisplayOn())
            func_00285C7C(func_002689F8((Model *)p->model), -1);
    }
    if ((!p->settings.nearOnly || near(p)) && p->f470)
        func_002460A0(func_00268A50((Model *)p->model), p);
    p->trigger.on = p->trigger.next;
    if (p->shapes)
        func_00384EF8(p->shapes, (Rows *)p->local, p);
    translate(scratch, current, (s128)p->position);
    func_00377EF8(p->transmitter, &scratch);
    func_00377E78(p->transmitter);
    if (p->snap)
        func_00383024(p->snap);
}
}
