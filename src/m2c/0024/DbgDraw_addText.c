#include "common.h"
#include <stdarg.h>

typedef struct {
    void *vt;
    u8 a, b, c;
    u8 pad[9];
    s128 position;
    char *text;
    s32 capacity, id;
    u8 reserved[4];
    char bytes[];
} Prim;

extern Prim *D_00649394;
extern u8 DebugPrimitive_Text_vtable[];
void DbgDrawState_add(const void *, Prim *);
u32 strlen(const char *);
char *strcpy(char *, const char *);
s128 simd_withW(s128, f32);
s32 vsnprintf(char *, u32, const char *, va_list);

/* Queues a formatted text at a place in the world, at the depth of that place; drawn with the next picture. */
void DbgDraw_addText(const void **opt, s128 v, const char *fmt, ...)
{
    char buf[2048];
    Prim *p, *out;
    va_list args;

    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    p = D_00649394;
    out = NULL;
    if (p) {
        char *dst;

        p->a = 1;
        p->b = 1;
        p->c = 0;
        p->vt = DebugPrimitive_Text_vtable;
        p->position = simd_withW(v, 1.0f);
        p->id = -1;
        p->capacity = (strlen(buf) + 16) & ~15;
        dst = p->bytes;
        p->text = dst;
        strcpy(dst, buf);
        out = p;
    }
    DbgDrawState_add(*opt, out);
}
