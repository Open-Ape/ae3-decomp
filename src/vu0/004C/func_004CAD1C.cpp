/* Advances the mark for the next page by one frame and puts it at its place. */
#include "text_panel.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Clip { u8 pad[8]; f32 length; };
struct NextPageMark { Clip *clip; };

extern "C" {
extern const TextName D_006DBB40, D_006DBB60, D_006DBB80;
void func_0038D9CC(void *, s32);
void func_0038DAF0(void *, f32);
void func_0038F10C(void *, f32);
void func_0038F560(void *, f32);
void func_0038F858(void *, f32, f32, f32);
void func_0038F3CC(void *, f32);
void func_0038EBB8(void *, f32, f32);
}

static inline bool isPlace(const TextPanel *self, const TextName &n)
{
    return equalHalf(self->style.nextPagePlace.lo, n.lo) && equalHalf(self->style.nextPagePlace.hi, n.hi);
}

static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 getX(s128 v) { return low(v); }
static inline f32 getY(s128 v) { return low((s128)__builtin_mips5900_prot3w((Words)v)); }

extern "C" void func_004CAD1C(TextPanel *self)
{
    TextName resource, specified, cursor;
    if (!self->nextPage || self->frame == self->nextPageFrame)
        return;
    self->nextPageFrame = self->frame;
    f32 step = 1.0f;
    self->nextPageTime += step;
    if (self->nextPageTime >= self->nextPage->clip->length)
        self->nextPageTime -= self->nextPage->clip->length;
    func_0038D9CC(self->nextPage, 4);
    func_0038DAF0(self->nextPage, step);
    func_0038F10C(self->nextPage, self->nextPageTime);
    func_0038F560(self->nextPage, self->nextPageTime);
    func_0038F858(self->nextPage, self->nextPageTime, step, step);
    func_0038F3CC(self->nextPage, self->nextPageTime);
    if (isPlace(self, resource = D_006DBB40))
        return;
    if (isPlace(self, specified = D_006DBB60)) {
        func_0038EBB8(self->nextPage, self->style.nextPageX, self->style.nextPageY);
    } else if (isPlace(self, cursor = D_006DBB80)) {
        Vec offset = (Vec)self->cursorOffset;
        s128 at = (s128)__builtin_mips5900_vadd(15, offset, (Vec)self->cursor, offset);
        func_0038EBB8(self->nextPage, getX(at), getY(at));
    }
}
