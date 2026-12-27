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
void PlatformEntity_limitValueSources(PlatformEntity *);
void deque_pushFront_PlatformMatrix(History *, const Rows *);
void _ZSt19__throw_range_errorPKc(const char *);
Iterator deque_addToIterator_PlatformMatrix(const Iterator *, s32);
s32 Model_setMatrix(Model *, const Rows *);
void deque_popBack_PlatformMatrix(History *);
Vec getPlayerPosition();
f32 Vector_dot(Vec, Vec);
void *Model_getShapes(Model *);
s32 SensorSet_submit(void *, PlatformEntity *, s32, s32);
s32 isDebugDisplayOn();
void SensorSet_draw(void *, s32);
void *Model_getCollision(Model *);
s32 ModelCollision_submit(void *, PlatformEntity *);
void TrapShadow_draw(void *, Rows *, PlatformEntity *);
void Matrix_construct(Rows *);
void InfTransmitter_setMatrix(void *, Rows *);
void InfTransmitter_transmit(void *);
void SnapPlayer_preDraw(void *);
Vec simd_Vector_make(f32, f32, f32, f32);

static inline f32 distance(PlatformEntity *p)
{
    Vec eye = getPlayerPosition();
    Vec d = __builtin_mips5900_vsub(15, eye, p->position, eye);
    return __builtin_sqrtf(Vector_dot(d, d));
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
    Matrix_construct(&m);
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
        PlatformEntity_limitValueSources(p);
    ++p->frames;
    bool show = p->updates > 0 && p->frames > 0;
    if (show) {
        s128 x = ((Rows *)p->local)->row[0], y = ((Rows *)p->local)->row[1], z = ((Rows *)p->local)->row[2], w = ((Rows *)p->local)->row[3];
        current.row[0] = x;
        current.row[1] = y;
        current.row[2] = z;
        current.row[3] = w;
    } else {
        Matrix_construct(&scratch);
        scale(current, scratch, simd_Vector_make(0, 0, 0, 0));
    }
    History &queue = (History &)p->history;
    deque_pushFront_PlatformMatrix(&queue, &current);
    /* matching device: keep the upper bound in s3 across the range check. */
    register u32 index asm("s3") = 1;
    __asm__("" : "+r"(index));
    u32 size = queue.size();
    if (size - 1 <= index)
        index = size - 1;
    if (index >= size)
        _ZSt19__throw_range_errorPKc(D_0071AC98);
    Model_setMatrix((Model *)p->model, deque_addToIterator_PlatformMatrix(&queue.begin, index).cur);
    ((Model *)p->model)->active = show & p->visible;
    if (queue.size() > 8)
        deque_popBack_PlatformMatrix(&queue);
    if (!p->settings.nearOnly || distance(p) < 300.0f) {
        if (p->f5BC)
            SensorSet_submit(Model_getShapes((Model *)p->model), p, -1, 0);
        if (isDebugDisplayOn())
            SensorSet_draw(Model_getShapes((Model *)p->model), -1);
    }
    if ((!p->settings.nearOnly || near(p)) && p->f470)
        ModelCollision_submit(Model_getCollision((Model *)p->model), p);
    p->trigger.on = p->trigger.next;
    if (p->shapes)
        TrapShadow_draw(p->shapes, (Rows *)p->local, p);
    translate(scratch, current, p->position);
    InfTransmitter_setMatrix(p->transmitter, &scratch);
    InfTransmitter_transmit(p->transmitter);
    if (p->snap)
        SnapPlayer_preDraw(p->snap);
}
}
