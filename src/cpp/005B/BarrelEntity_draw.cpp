// BarrelEntity_draw: for an active path, plays its sound when it has none, then in debug mode draws the path in white
// (sampled every 0.1) with its name and a green box at both ends.
#include "game/entity/BarrelEntity.h"

typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack two floating-point lanes without conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack two floating-point lanes without conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Vec {
    v4si v;
    Vec() {}
    Vec(const Vec &o) { v = o.v; }
};

struct PathPoint {
    Vec pos;
    v4si v[2];
};

struct Path {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual f32 Length() throw();
    virtual void GetPoint(f32 t, PathPoint *out, s32 flags) throw();
};

struct PathRef {
    Path *path;
};

extern "C" {
void shadow_addBelow(s128, s32, f32, f32) throw();
s32 isDebugDisplayOn(void) throw();
void drawDebugTextAt(v4si pos, const char *fmt, ...) throw();
void drawDebugSphere(v4si pos, v4si color, f32 size) throw();
void DbgDraw_addLine(DbgDraw *, v4si, v4si, v4si, v4si) throw();
}

static inline void Box(const v4si &pos)
{
    drawDebugSphere(pos, Vec4(0.0f, 1.0f, 0.0f, 1.0f), 10.0f);
}

extern "C" void BarrelEntity_draw(BarrelEntity *self)
{
    if (!self->drawn)
        return;
    if (self->shape == 0)
        shadow_addBelow(self->position, 0, (self->settings.radius + self->settings.radius) * self->settings.shapeScale, 500.0f);
    if (!isDebugDisplayOn())
        return;
    f32 len = ((PathRef *)self->path)->path->Length();
    /* The original path assumes at least one sample. */
    v4si prev;
    s32 i = 0;
    for (f32 t = 0.0f; t < len; t += 0.1f, i++) {
        PathPoint p;
        ((PathRef *)self->path)->path->GetPoint(t, &p, 0x111);
        Vec cur = p.pos;
        v4si v = cur.v;
        if (i > 0) {
            DbgDraw &d = GetD_0072C6E0();
            DbgDraw_addLine(&d, prev, Vec4(1.0f, 1.0f, 1.0f, 1.0f), v, Vec4(1.0f, 1.0f, 1.0f, 1.0f));
        }
        prev = v;
        if (i == 0) {
            drawDebugTextAt(v, "[%s] starts", &self->settings.path);
            Box(v);
        }
    }
    drawDebugTextAt(prev, "[%s] ends", &self->settings.path);
    Box(prev);
}
