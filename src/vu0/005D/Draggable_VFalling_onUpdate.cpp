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
typedef struct { u8 pad[0x14]; u8 *data; u8 pad18[0x28]; f32 timer; } Draggable_VFalling;
typedef struct { void *table; u8 pad[0x3C]; f32 timer; int mode; bool flag; } EntityState;
extern char D_00717E18[], VFix_vtable[];
extern "C" {
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name *);
void EntityState_changeTo(Draggable_VFalling *, EntityState *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
}

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

static inline void notify(Draggable_VFalling *self)
{
    EntityState *e = (EntityState *)operator new(0x50);
    const Name &key = Octaword_fromText(D_00717E18);
    EntityState_construct_base(e, &key);
    e->table = VFix_vtable;
    Timer_set(&e->timer, 0.0f);
    EntityState_changeTo(self, e);
}

struct Matrix { u128 row[4]; };
extern "C" void Matrix_construct(Matrix *);
extern "C" Matrix *Matrix_makeTranslation(Matrix *, Vec);

static inline Matrix translate(Vec v)
{
    Matrix tmp;
    Matrix_construct(&tmp);
    return *Matrix_makeTranslation(&tmp, v);
}

/* Moves a draggable object down by 0.5 units per picture and fixes it in place when it is 0.01 units above the ground
 * or less. */
extern "C" void Draggable_VFalling_onUpdate(Draggable_VFalling *self)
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
