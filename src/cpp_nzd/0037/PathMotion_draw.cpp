#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

/* matching device: assemble the two colors from pairs of floating words. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* The source and transform follow the adjacent virtual sampling code. */
struct Transform { s128 pos, rotation, scale; };
struct Source {
    virtual ~Source();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual f32 duration();
    virtual void sample(f32, Transform *, s32);
};
struct Holder {
    Source *p;
    ~Holder() { delete p; }
};
struct Object {
    u8 pad[0xB0];
    void *source;
    u8 gap[0x68];
    s32 frame;
};

extern "C" {
extern const char D_0071A088[];
void I3dMotionHandle_construct(Holder *, void *) throw();
void drawDebugLine(s128, s128, s128);
void drawDebugTextAt(s128, const char *, ...);

/* Debug display of the whole path as a line with a running white piece and the time in seconds at every tenth point. */
void PathMotion_draw(Object **self)
{
    Holder *h = new Holder;
    I3dMotionHandle_construct(h, (*self)->source);
    f32 end = h->p->duration();
    /* matching device: preserve the previous sample across calls in s2. */
    register s128 previous asm("s2");
    s32 i = 0;
    for (f32 time = 0.0f; time < end; time += 0.1f, ++i) {
        /* matching device: group the copied point with the virtual call output. */
        struct { Transform transform; s128 point; } sample;
        h->p->sample(time, &sample.transform, 0x111);
        s128 point = sample.point = sample.transform.pos;
        if (i > 0) {
            if ((i & 31) == ((*self)->frame & 31))
                drawDebugLine(previous, point, Pack(1, 1, 1, 1));
            else
                drawDebugLine(previous, point, Pack(1, 0, 0, 1));
        }
        previous = point;
        /* matching device: -mno-check-zero-division keeps the remainder sequence. */
        if (i % 10 == 0)
            drawDebugTextAt(point, D_0071A088, (double)time);
    }
    ++(*self)->frame;
    delete h;
}
}
