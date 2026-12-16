/* matching device: -fno-optimize-sibling-calls and -fno-regmove preserve the update order and registers. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

typedef struct {
    u8 pad00[0x14];
    s32 pulse;
    u8 pad18[0x38];
    f32 x, y;
    u8 pad58[4];
    s32 color;
    s32 alpha, limit, step;
    u8 pad6C[0x20];
    u8 blink;
    u8 pad8D[0x13];
    s32 increment;
    u8 padA4[4];
    u8 fading;
    s32 fade;
    f32 intensity;
    u8 padB4[0x40];
    u8 conditional;
    void **child;
    u8 active;
    u8 padFD[11];
    s32 state;
    u8 start;
    s32 timer;
    u8 pad114[0x1C];
    s32 frame;
} Item;

extern s8 D_0073A068, D_0073A070;
extern v4sf D_0073A080, D_0073A090;
void func_001E3264(void *);
void func_001ECCD8(void **);
u8 func_001E9518(void);
void func_001F0268(Item *);
void func_004CAA28(Item *, s32);
unsigned long func_003B11D0(s32, s32, s32, s32, f32);

static inline v4sf Pair(f32 x, f32 y)
{
    v4si low, high;
    /* matching device: the two intermediate ppacw pairs feed the final vector pack */
    __asm__("ppacw %0,%1,%2" : "=r"(low) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(0.0f), "r"(0.0f));
    return (v4sf)__builtin_mips5900_ppacw(high, low);
}

static inline f32 Low(v4si v)
{
    f32 f;
    /* matching device: extract the low word of the vector */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline s32 Clamp(s32 value, s32 limit)
{
    v4si hi, lo;
    s32 x, y;
    /* matching device: packed integer min and max followed by signed low-word reads */
    __asm__("pmaxw %0,%1,%2" : "=r"(lo) : "r"(value), "r"(0));
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(lo));
    __asm__("pminw %0,%1,%2" : "=r"(hi) : "r"(x), "0"(limit));
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(hi));
    return y;
}

void func_001E3270(Item *p)
{
    ++p->frame;
    if (p->start) {
        p->start = 0;
        func_001E3264(p);
    }
    p->timer += p->increment;
    if (p->timer >= 256)
        p->timer = 255;
    if (p->child)
        func_001ECCD8(p->child);

    if (!D_0073A068) {
        D_0073A080 = Pair(1.0f, 1.0f);
        D_0073A068 = 1;
    }
    if (!D_0073A070) {
        D_0073A090 = Pair(0.33333f, 0.33333f);
        D_0073A070 = 1;
    }
    v4sf pos = Pair(p->x, p->y);
    v4sf diff = __builtin_mips5900_vsub(15, D_0073A080, pos, diff);
    v4sf offset = __builtin_mips5900_vmul(15, diff, D_0073A090, offset);
    p->x += Low((v4si)offset);
    p->y += Low(__builtin_mips5900_prot3w((v4si)offset));

    if (p->fading) {
        p->fade -= 32;
        p->fade = Clamp(p->fade, 255);
    }
    if (!p->blink)
        p->pulse = 255;
    else
        p->pulse = (p->pulse + 10) & 255;
    p->alpha += p->step;
    p->alpha = Clamp(p->alpha, p->limit);
    s32 opacity = p->alpha * p->pulse >> 8;
    opacity = opacity * p->fade >> 8;
    opacity = (s32)(opacity * p->intensity);
    s32 visible = 1;
    if (p->conditional)
        visible = func_001E9518() != 0;
    if (visible) {
        if (p->intensity != 0.0f)
            func_004CAA28(p, opacity);
    } else {
        p->color = (s32)func_003B11D0(0, 0, 0, 0, 0.0f);
        p->state = 0;
        p->active = 0;
    }
    if (p->fade <= 0)
        func_001F0268(p);
}
