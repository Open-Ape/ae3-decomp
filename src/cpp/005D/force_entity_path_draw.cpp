// Debug drawing of a path: samples it every 0.1 and joins the samples with red lines. The line whose number matches
// the frame counter (modulo 8) is white. Labels mark the start and the end.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack two floating-point lanes without conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack two floating-point lanes without conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* The result replaces the upper pair, which fixes its register. */
    zw = __builtin_mips5900_ppacw(zw, xy);
    return zw;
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

/* Layout inferred from the accesses here and in the callees. Names are guesses except the class name in the label. */
struct ForceEntity {
    u8 pad0[0x10];
    char name[0xF4];
    PathRef *ref;
    void *model;
    u8 pad10C[0xC];
    s32 frame;
};

extern "C" {
extern const f32 D_00718480; /* 0.1f */
s32 func_0037A7AC(void) throw();
void func_0037A598(v4si pos, const char *fmt, ...) throw();
void func_00379150(v4si from, v4si to, v4si color) throw();
void func_00378640(void *model) throw();
}

/* matching device: form the whole address of the step first, as retail does for its constants. */
static inline f32 step()
{
    const f32 *p;
    asm("la %0,%1" : "=r"(p) : "i"(&D_00718480));
    return *p;
}

extern "C" void func_005DB80C(ForceEntity *self)
{
    if (func_0037A7AC()) {
        f32 len = self->ref->path->Length();
        /* The original path assumes at least one sample. */
        v4si prev;
        s32 i = 0;
        f32 t;
        for (t = 0.0f; t < len; t += step(), i++) {
            PathPoint p;
            self->ref->path->GetPoint(t, &p, 0x111);
            Vec cur = p.pos;
            v4si v = cur.v;
            if (i > 0) {
                if ((i & 7) == (self->frame & 7))
                    func_00379150(prev, v, Vec4(1.0f, 1.0f, 1.0f, 1.0f));
                else
                    func_00379150(prev, v, Vec4(1.0f, 0.0f, 0.0f, 1.0f));
            }
            prev = v;
            if (i == 0)
                func_0037A598(v, "ForceEntity:name[%s]\nstart:%f", self->name, t);
        }
        func_0037A598(prev, "end:%f\n", t);
    }
    func_00378640(self->model);
}
