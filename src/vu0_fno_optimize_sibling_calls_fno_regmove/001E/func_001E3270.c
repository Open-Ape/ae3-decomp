/* matching device: -fno-optimize-sibling-calls and -fno-regmove preserve the update order and registers. */
#include "text_letter.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

extern s8 D_0073A068, D_0073A070;
extern v4sf D_0073A080, D_0073A090;
void func_001E3264(void *);
void func_001ECCD8(void **);
u8 func_001E9518(void);
void func_001F0268(TextLetter *);
void func_004CAA28(TextLetter *, s32);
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

#ifdef VERSION_SCPS_15096
void func_001E3270(TextLetter *p)
{
    ++p->frame;
    if (p->begins) {
        p->begins = 0;
        func_001E3264(p);
    }
    p->fade += p->style.fadeStep;
    if (p->fade >= 256)
        p->fade = 255;
    if (p->motion)
        func_001ECCD8(p->motion);

    p->style.growX += (1.0f - p->style.growX) * 0.3333333f;
    p->style.growY += (1.0f - p->style.growY) * 0.3333333f;

    if (p->leaves) {
        p->rest -= 32;
        p->rest = Clamp(p->rest, 255);
    }
    if (!p->style.blinks)
        p->pulse = 255;
    else
        p->pulse = (p->pulse + 10) & 255;
    p->style.fadeIn += p->style.fadeInStep;
    p->style.fadeIn = Clamp(p->style.fadeIn, p->style.fadeInLimit);
    s32 opacity = p->style.fadeIn * p->pulse >> 8;
    opacity = opacity * p->rest >> 8;
    opacity = (s32)(opacity * p->opacity);
    s32 visible = 1;
    if (p->isReading)
        visible = func_001E9518() != 0;
    if (visible) {
        if (p->opacity != 0.0f) {
            v4si pair;
            /* matching device: duplicate the scale into both word pairs. */
            __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(256.0f));
            v4sf scale = (v4sf)__builtin_mips5900_ppacw(pair, pair);
            v4si factors = (v4si)__builtin_mips5900_vmul(15, *(v4sf *)&p->tint, scale, scale);
            typedef long long v2di __attribute__((vector_size(16)));
            v4si upper = (v4si)__builtin_mips5900_pcpyud((v2di)factors, (v2di)(s128)0);
            /* matching device: retain both field addresses across the channel multiplications. */
            register s32 *state asm("s6") = &p->alpha;
            register Color *color asm("s5") = &p->style.color;
            asm("" : "+r"(state), "+r"(color));
            s32 r = (s32)Low(factors);
            f32 z;
            /* matching device: read Z before rotating the upper pair in place. */
            asm("sll %0,%1,0\n\tprot3w %1,%1" : "=&r"(z), "+r"(upper));
            s32 b = (s32)z;
            s32 g = (s32)Low(__builtin_mips5900_prot3w(factors));
            s32 a = (s32)Low(upper);
            p->alpha = ((opacity * a >> 8) * p->fade) >> 8;
            s32 red = (s32)((p->style.red * r) >> 8);
            s32 green = (s32)((p->style.green * g) >> 8);
            s32 blue = (s32)((p->style.blue * b) >> 8);
            u64 result = func_003B11D0(red, green, blue, *state, (f32)p->style.q);
            /* matching device: prepare the flag before storing the result. */
            s32 shown = 1;
            asm("" : "+r"(shown) : : "memory");
            *color = result;
            SET_TEXT_FLAG(p->shown, shown);
        }
    } else {
        p->style.color = func_003B11D0(0, 0, 0, 0, 0.0f);
        p->alpha = 0;
        p->shown = 0;
    }
    if (p->rest <= 0)
        func_001F0268(p);
}
#else
void func_001E3270(TextLetter *p)
{
    ++p->frame;
    if (p->begins) {
        p->begins = 0;
        func_001E3264(p);
    }
    p->fade += p->style.fadeStep;
    if (p->fade >= 256)
        p->fade = 255;
    if (p->motion)
        func_001ECCD8(p->motion);

    if (!D_0073A068) {
        D_0073A080 = Pair(1.0f, 1.0f);
        D_0073A068 = 1;
    }
    if (!D_0073A070) {
        D_0073A090 = Pair(0.33333f, 0.33333f);
        D_0073A070 = 1;
    }
    v4sf pos = Pair(p->style.growX, p->style.growY);
    v4sf diff = __builtin_mips5900_vsub(15, D_0073A080, pos, diff);
    v4sf offset = __builtin_mips5900_vmul(15, diff, D_0073A090, offset);
    p->style.growX += Low((v4si)offset);
    p->style.growY += Low(__builtin_mips5900_prot3w((v4si)offset));

    if (p->leaves) {
        p->rest -= 32;
        p->rest = Clamp(p->rest, 255);
    }
    if (!p->style.blinks)
        p->pulse = 255;
    else
        p->pulse = (p->pulse + 10) & 255;
    p->style.fadeIn += p->style.fadeInStep;
    p->style.fadeIn = Clamp(p->style.fadeIn, p->style.fadeInLimit);
    s32 opacity = p->style.fadeIn * p->pulse >> 8;
    opacity = opacity * p->rest >> 8;
    opacity = (s32)(opacity * p->opacity);
    s32 visible = 1;
    if (p->isReading)
        visible = func_001E9518() != 0;
    if (visible) {
        if (p->opacity != 0.0f)
            func_004CAA28(p, opacity);
    } else {
        p->style.color = (s32)func_003B11D0(0, 0, 0, 0, 0.0f);
        p->alpha = 0;
        p->shown = 0;
    }
    if (p->rest <= 0)
        func_001F0268(p);
}
#endif
