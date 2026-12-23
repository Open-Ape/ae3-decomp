#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: retain the original upper pair while inserting Y */
static inline Vec setY(Vec input, f32 y)
{
    /* matching device: carry the translated vector across the matrix initializer */
    register s128 v asm("s0") = (s128)input;
    f32 lane = y;
    __asm__("pextlw %1,%1,%0\n\tpcpyud %0,%0,%0\n\tpcpyld %0,%0,%1"
            : "+r"(v), "+r"(lane));
    return (Vec)v;
}

typedef struct { u128 a, b; } Name;
typedef struct { u8 pad[0x14]; u8 *data; u8 pad18[0x28]; f32 timer; } Task;
typedef struct { void *table; u8 pad[0x3C]; f32 timer; int mode; bool flag; } Event;
extern char D_00717E18[], D_006B4D20[];
extern "C" {
Name func_0035AB88(const char *);
void func_00378100(Event *, const Name *);
void func_003781D0(Task *, Event *);
void func_0037A6DC(f32 *, f32);
void func_0037A738(f32 *, f32);
f32 func_0037A6E4(f32 *);
}

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

static inline void notify(Task *self)
{
    Event *e = (Event *)operator new(0x50);
    const Name &key = func_0035AB88(D_00717E18);
    func_00378100(e, &key);
    e->table = D_006B4D20;
    func_0037A6DC(&e->timer, 0.0f);
    func_003781D0(self, e);
}

struct Matrix { u128 row[4]; };
extern "C" void func_00441F40(Matrix *);
extern "C" Matrix *func_0047DAE4(Matrix *, Vec);

static inline Matrix translate(Vec v)
{
    Matrix tmp;
    func_00441F40(&tmp);
    return *func_0047DAE4(&tmp, v);
}

extern "C" void func_005D6014(Task *self)
{
    /* matching device: VU constant register */
    register Vec unit asm("vf0");
    u8 *data = self->data;
    Vec offset = setY(unit, -0.5f);
    Matrix m = translate(offset);
    FIELD(data, Matrix, 0x340) = m;
    if (FIELD(self->data, f32, 0x338) <= 0.01f)
        notify(self);
}
