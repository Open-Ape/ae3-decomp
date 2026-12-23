/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
#include "game/entity/DraggableEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, w; };
typedef simd::Octaword Name;
extern "C" void func_00441F40(Matrix *);

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

struct State;
extern "C" {
void Timer_advance(f32 *, f32);
void EntityStateMachine_update(void *);
Name Octaword_fromText(const char *);
Matrix func_0037F978(State **, const void *);
Matrix *func_0037FF10(State **);
Matrix *func_0037FF04(State **);
extern const char D_00717EE0[];

static inline s32 equal(s128 a, s128 b)
{
    s128 eq = m2c_ee_pceqw(a, b);
    s32 same;
    /* matching device: reduce the comparison to a 32-bit flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same;
}

static inline bool isPlaying(const DraggableEntity *self, const Name &name)
{
    return equal(self->settings.tripBehavior.lo, name.lo) && equal(self->settings.tripBehavior.hi, name.hi);
}

void DraggableEntity_update(DraggableEntity *self)
{
    Timer_advance(&self->time, 1.0f);
    Timer_advance(&self->f198, 1.0f);
    Timer_advance(&self->dragTime, 1.0f);
    EntityStateMachine_update(self->states);
    Name name = Octaword_fromText(D_00717EE0);
    if (isPlaying(self, name)) {
        *(Matrix *)self->drag = Identity();
    } else if (self->time > 0.1f) {
        func_0037F978((State **)self->path, self->world);
        if (self->dragTime > 0.2f)
            *(Matrix *)self->drag = *func_0037FF10((State **)self->path);
        else
            *(Matrix *)self->drag = Identity();
        *(Matrix *)self->world = *func_0037FF04((State **)self->path);
    }
}
}
