#include "text_panel.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack two pairs of raw float lanes before interleaving */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Manager {};
struct NextPageMark {
    void *items;
    s32 count, index;
    void *data;
    s32 a, b, c;
};

extern "C" {
extern Manager *D_006A3320;
extern char D_006DBB10[], D_006DBB20[], D_006DBB28[];
extern const s32 D_00649DC4;
s32 func_0038FCC4(Manager *, const char *, const char *, const char *);
void func_0038D2DC(NextPageMark *, s32);
void func_0038D610(NextPageMark *, s32);
void func_0038E364(NextPageMark *, s32);
void func_0038DAF0(NextPageMark *, f32);
void func_0038E0F4(NextPageMark *, s32);
}

/* matching device: take the low lane of a packed float vector */
static inline f32 GetX(v4si v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=&r"(x) : "r"(v));
    return x;
}

static inline Manager *GetManager()
{
    if (!D_006A3320)
        D_006A3320 = new Manager;
    return D_006A3320;
}

/* Creates the mark for the next page. "box" is the place and the size of the last letter. */
extern "C" void func_004CAB4C(TextPanel *self, v4si box)
{
    if (self->showsNextPage && func_0038FCC4(GetManager(), D_006DBB10, D_006DBB20, D_006DBB28)) {
        NextPageMark *g = new NextPageMark;
        g->items = 0;
        g->index = 0;
        g->count = 0;
        g->data = 0;
        g->a = 0;
        g->b = 0;
        self->nextPage = g;
        func_0038D2DC(g, func_0038FCC4(GetManager(), D_006DBB10, D_006DBB20, D_006DBB28));
        func_0038D610(g, 12);
        func_0038E364(self->nextPage, 2);
        func_0038DAF0(self->nextPage, 0.0f);
        func_0038E0F4(self->nextPage, 5);
        self->nextPageTime = 0;
        f32 width = 512.0f;
        v4si cursor = Vec4(GetX(box) / width, GetX(__builtin_mips5900_prot3w(box)) / D_00649DC4, 1.0f, 1.0f);
        *(v4si *)&self->cursorOffset = Vec4(-0.85f, -0.8f, 0.0f, 0.0f);
        *(v4si *)&self->cursor = cursor;
    }
}
