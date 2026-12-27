/* Debug-draw: build a scaled-vector primitive in the primitive list and commit it. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Opt {
    bool a;
    bool b;
};

struct Flags {
    bool b0;
    bool b1;
    bool b2;

};

struct Prim {
    virtual u8 *draw(u8 *pkt);
    virtual void v1();
    virtual s32 alive();
    virtual s32 size();
    Flags flags;
    Prim() { flags.b2 = false; flags.b0 = true; flags.b1 = true; }
};

struct Owner {
    const Opt *opt;
};

extern "C" {
s128 simd_withW(s128 v, f32 s);
void DbgDrawState_add(const Opt *o, Prim *p);
}

struct DebugPrimitive_FadingMarker : Prim {
    v4si v;
    f32 f;
    v4si w;
    f32 s;
    DebugPrimitive_FadingMarker(v4si a, f32 b, v4si c)
    {
        v4si t = (v4si)simd_withW((s128)a, 1.0f);
        bool on = true;
        /* matching device: keep the flag separate from the call argument. */
        __asm__ __volatile__("" : "+r"(on));
        v = t;
        /* matching device: extend the lifetime of on across adjacent operations. */
        __asm__ volatile("" : "+r"(on));
        flags.b2 = on;
        f = b;
        w = c;
        s = 1.0f;
    }
    u8 *draw(u8 *pkt);
    void v1();
    s32 alive();
    s32 size();
};

extern "C" {
extern Prim *D_00649394;
void DbgDraw_addFadingMarker(const Owner *o, v4si a, v4si c, f32 b);
}

void DbgDraw_addFadingMarker(const Owner *o, v4si a, v4si c, f32 b)
{

    Prim *p = new (D_00649394) DebugPrimitive_FadingMarker(a, b, c);
    DbgDrawState_add(o->opt, p);
}
