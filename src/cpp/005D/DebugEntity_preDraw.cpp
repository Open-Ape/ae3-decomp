#include "game/entity/DebugEntity.h"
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

typedef simd::Octaword Name;

struct Matrix { s128 row[4]; };

extern "C" {
s32 func_002460A0(void *, DebugEntity *);
s32 func_00267F8C(s32, void *);
void *func_002689F8(s32);
void *func_00268A50(s32);
void func_0028572C(s32, s128, Matrix *, s128, DebugEntity *, s32);
s32 func_00285C44(void *, DebugEntity *, s32, s32);
Matrix *func_00359E74(Matrix *, s128);
Name Octaword_fromText(const char *);
void *func_0037A1CC(DebugEntityTransform *);
void func_00441F40(Matrix *);
extern const char D_00717C78[];
}

/* matching device: compare the two halves in order and keep a byte result. */
static inline bool Match(const DebugEntity *self, const Name &n)
{
    return Eq128(self->settings.type.lo, n.lo) && Eq128(self->settings.type.hi, n.hi);
}

extern "C" void DebugEntity_preDraw(DebugEntity *self)
{
    self->touched = false;
    self->hit = false;
    func_00267F8C((s32)self->model, func_0037A1CC(&self->transform));
    self->trigger.on = self->trigger.next;
    Name n = Octaword_fromText(D_00717C78);
    if (Match(self, n)) {
        Matrix copy;
        Matrix m;
        s128 rot = (s128)self->transform.rotation;
        /* matching device: pack the low pair before the high pair. */
        s128 xy = m2c_ee_ppacw_bits(10.0f, 10.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, 10.0f);
        s128 size = m2c_ee_ppacw(zw, xy);
        func_00441F40(&m);
        copy = *func_00359E74(&m, rot);
        func_0028572C(1, (s128)self->transform.position, &copy, size, self, 0);
    }
    func_00285C44(func_002689F8((s32)self->model), self, -1, 0);
    func_002460A0(func_00268A50((s32)self->model), self);
}
