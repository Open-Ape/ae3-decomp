// func_005BDD6C: for an active path, plays its sound when it has none, then in debug mode draws the path in white
// (sampled every 0.1) with its name and a green box at both ends.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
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

struct Rail {
    u8 pad[0x30];
    v4si pos;
    u8 pad40[0xA0];
    char name[0x28];
    f32 f108;
    u8 pad10C[4];
    f32 f110;
    u8 pad114[0x40];
    PathRef *ref;
    u8 pad158[0x88];
    bool active;
    u8 pad1E1[0x97];
    s32 sound;
};

extern "C" {
void func_00285EEC(s128, s32, f32, f32) throw();
s32 func_0037A7AC(void) throw();
void func_0037A598(v4si pos, const char *fmt, ...) throw();
void func_003794F8(v4si pos, v4si color, f32 size) throw();
void func_00247A9C(DbgDraw *, v4si, v4si, v4si, v4si) throw();
}

static inline void Box(const v4si &pos)
{
    func_003794F8(pos, Vec4(0.0f, 1.0f, 0.0f, 1.0f), 10.0f);
}

extern "C" void func_005BDD6C(Rail *r)
{
    if (!r->active)
        return;
    if (r->sound == 0)
        func_00285EEC((s128)r->pos, 0, (r->f108 + r->f108) * r->f110, 500.0f);
    if (!func_0037A7AC())
        return;
    f32 len = r->ref->path->Length();
    /* The original path assumes at least one sample. */
    v4si prev;
    s32 i = 0;
    for (f32 t = 0.0f; t < len; t += 0.1f, i++) {
        PathPoint p;
        r->ref->path->GetPoint(t, &p, 0x111);
        Vec cur = p.pos;
        v4si v = cur.v;
        if (i > 0) {
            DbgDraw &d = GetD_0072C6E0();
            func_00247A9C(&d, prev, Vec4(1.0f, 1.0f, 1.0f, 1.0f), v, Vec4(1.0f, 1.0f, 1.0f, 1.0f));
        }
        prev = v;
        if (i == 0) {
            func_0037A598(v, "[%s] starts", r->name);
            Box(v);
        }
    }
    func_0037A598(prev, "[%s] ends", r->name);
    Box(prev);
}
