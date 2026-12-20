#include "common.h"
#include "m2c_ee_packed.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 Eq128(u128 a, u128 b)
{
    Words cmp = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)cmp);
    s32 result;
    /* matching device: reduce the packed comparison with nor and sltiu. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Name {
    u128 lo, hi;
};

struct Matrix { s128 row[4]; };

/* Layout inferred from the key test and matrix setup. */
struct Self {
    u8 pad0[0x5C];
    u8 current;
    u8 pad5D[0x6C - 0x5D];
    u8 initial;
    u8 pad6D[0x90 - 0x6D];
    Name name;
    u8 padB0[0x110 - 0xB0];
    s128 pos, rot;
    u8 pad130[0x180 - 0x130];
    s32 id;
    bool flag184, flag185;
};

extern "C" {
s32 func_002460A0(void *, Self *);
s32 func_00267F8C(s32, void *);
void *func_002689F8(s32);
void *func_00268A50(s32);
void func_0028572C(s32, s128, Matrix *, s128, Self *, s32);
s32 func_00285C44(void *, Self *, s32, s32);
Matrix *func_00359E74(Matrix *, s128);
Name func_0035AB88(const char *);
void *func_0037A1CC(s128 *);
void func_00441F40(Matrix *);
extern const char D_00717C78[];
}

/* matching device: compare the two halves in order and keep a byte result. */
static inline bool Match(const Self *self, const Name &n)
{
    return Eq128(self->name.lo, n.lo) && Eq128(self->name.hi, n.hi);
}

extern "C" void func_005D4010(Self *self)
{
    self->flag184 = false;
    self->flag185 = false;
    func_00267F8C(self->id, func_0037A1CC(&self->pos));
    self->current = self->initial;
    Name n = func_0035AB88(D_00717C78);
    if (Match(self, n)) {
        Matrix copy;
        Matrix m;
        s128 rot = self->rot;
        /* matching device: pack the low pair before the high pair. */
        s128 xy = m2c_ee_ppacw_bits(10.0f, 10.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, 10.0f);
        s128 size = m2c_ee_ppacw(zw, xy);
        func_00441F40(&m);
        copy = *func_00359E74(&m, rot);
        func_0028572C(1, self->pos, &copy, size, self, 0);
    }
    func_00285C44(func_002689F8(self->id), self, -1, 0);
    func_002460A0(func_00268A50(self->id), self);
}
