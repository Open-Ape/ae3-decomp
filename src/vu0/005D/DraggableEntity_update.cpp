/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
#include "game/entity/DraggableEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, w; };
typedef simd::Octaword Name;
extern "C" void Matrix_construct(Matrix *);

static inline Matrix Identity()
{
    Matrix m;
    Matrix_construct(&m);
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
Matrix PathMotion_update(State **, const void *);
Matrix *PathMotion_getStep(State **);
Matrix *PathMotion_getMatrix(State **);
extern const char D_00717EE0[];

static inline bool isPlaying(const DraggableEntity *self, const Name &name)
{
    return sameName(self->settings.tripBehavior.lo, name.lo) && sameName(self->settings.tripBehavior.hi, name.hi);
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
        PathMotion_update((State **)self->path, self->world);
        if (self->dragTime > 0.2f)
            *(Matrix *)self->drag = *PathMotion_getStep((State **)self->path);
        else
            *(Matrix *)self->drag = Identity();
        *(Matrix *)self->world = *PathMotion_getMatrix((State **)self->path);
    }
}
}
