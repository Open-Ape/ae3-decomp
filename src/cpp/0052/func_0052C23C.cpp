#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Layouts follow the update function in func_0052CE28.cpp; field names are inferred. */
struct Name { s128 lo, hi; };

struct Menu {
    void *vt;
    s32 unk4;
    s32 columns;
    u8 padC[0x114];
    s128 position;
    s128 scale;
    s32 count;
    u8 pad144[0x6C];
    void *task;
    bool initialized;
    u8 pad1B5[0xB];
    Name n1C0, n1E0, n200, n220, n240, lower, upper, n2A0, n2C0, n2E0;
    u8 pad300[0x1C];
    bool twoRows;
};

extern "C" {
extern s32 D_00649910;
extern s32 D_006B00E0[];
extern const char D_006F1600[], D_006F1618[], D_006F1630[], D_006F1648[];
extern const char D_006F1660[], D_006F1678[], D_006F1690[], D_006F16A8[];
extern const char D_006F16C0[], D_006F16D8[], D_006F16F0[];
Name Octaword_fromText(const char *);
void func_003885BC(void *);
void func_0052B048(Menu *);
}

/* matching device: asm for the pack of two floats taken from general registers */
static inline v4si Pair(f32 lo, f32 hi)
{
    v4si r;
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static inline s128 Join(v4si lo, v4si hi)
{
    return (s128)__builtin_mips5900_ppacw(hi, lo);
}

static inline void Assign(Name &name, const char *text)
{
    name = Octaword_fromText(text);
}

extern "C" void func_0052C23C(Menu *self)
{
    func_0052B048(self);
    self->vt = D_006B00E0;
    func_003885BC(&self->task);
    /* matching device: the plain word store keeps this ahead of the vector constants */
    *(s32 *)((char *)self + 4) = 0;
    self->initialized = 0;
    v4si zw = Pair(1.0f, 0.0f);
    v4si size = Pair(0.6f, 0.8f);
    v4si origin = Pair(130.0f, 392.0f);
    s128 position = Join(origin, zw);
    s128 scale = Join(size, zw);
    self->columns = 15;
    self->position = position;
    self->scale = scale;
    self->count = 16;
    bool first = D_00649910 == 0;
    self->n1C0 = Octaword_fromText(D_006F1600);
    self->n1E0 = Octaword_fromText(D_006F1618);
    self->n200 = Octaword_fromText(D_006F1630);
    self->n220 = Octaword_fromText(D_006F1648);
    self->n240 = Octaword_fromText(D_006F1660);
    Assign(self->lower, first ? D_006F1678 : D_006F16F0);
    self->upper = Octaword_fromText(D_006F1690);
    self->n2A0 = Octaword_fromText(D_006F16A8);
    self->n2C0 = Octaword_fromText(D_006F16C0);
    self->n2E0 = Octaword_fromText(D_006F16D8);
    self->twoRows = 0;
}
