#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Inferred from the debug segment caller and the primitive list update. */
struct Segment {
    void *vtable;
    bool flag4, flag5, translucent;
    u8 pad7[9];
    v4si from, to;
    f32 size;
    u8 pad34[12];
    v4si color;
};

struct Opt;
struct DrawContext { const Opt *options; };

extern "C" {
extern Segment *D_00649394;
extern u8 DebugPrimitive_Capsule_vtable[];
f32 Vector_getW(v4si);
void DbgDrawState_add(const Opt *, Segment *);
}

/* Queues a cylinder with round ends between two points, with a color and a radius; drawn with the next picture. */
extern "C" void DbgDraw_addCapsule(DrawContext *draw, v4si from, v4si to, v4si color, f32 size)
{
    Segment *out;
    Segment *line = D_00649394;
    if (line) {
        line->vtable = DebugPrimitive_Capsule_vtable;
        /* matching device: finish the vtable store before setting the flags. */
        asm("" : "+m"(line->vtable));
        line->from = from;
        line->to = to;
        line->size = size;

        /* matching device: keep the initial byte clear ahead of the color store. */
        asm("sb $0,%0" : "=m"(line->translucent));
        line->flag4 = true;
        line->flag5 = true;
        line->color = color;
        /* matching device: preserve the clear through the adjacent flag stores. */
        asm("" :: "m"(line->translucent));

        f32 alpha = Vector_getW(color);
        out = line;
        if (alpha != 1.0f)
            line->translucent = true;
    } else {
        out = 0;
    }

    DbgDrawState_add(draw->options, out);
}
