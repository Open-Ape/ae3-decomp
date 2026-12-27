#include "common.h"

/* Places the camera for a cut: ahead of the subject, behind it, on it, or by a task.
   Field names are inferred. */

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Subject {
    u8 pad0[0x40];
    s128 pos;
};

struct Slot {
    Subject *subject;
    s32 unk4;
};

struct Task {
    struct Methods {
        void *unk0;
        void (*run)(Task *);
    } *methods;
};

struct View;

struct Self {
    u8 pad0[0x1668];
    s32 current;
    u8 pad166C[0x24];
    Vec eye;
    s128 target;
    u8 pad16B0[4];
    Slot slots[21];
    u8 pad175C[4];
    Vec velocity;
};

extern "C" {
extern View *D_0064943C;
extern f32 game_pictureRate;
u32 Task_getStep(Task *);
/* matching device: pass the up vector in vector form; the definition takes a 128-bit integer. */
void SceneCamera_lookAt(View *, s128, s128, Vec, f32);
void ApeThrowGame_runCamera(Self *, Task *);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec Scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec Negate(Vec v)
{
    Vec zero;
    zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* Task that points the camera: at a fixed aim, at the flying ape from ahead or behind along its flight, or at the ape
 * from a fixed place. */
void ApeThrowGame_runCamera(Self *self, Task *task)
{
    switch (Task_getStep(task)) {
    case 0:
        break;
    case 1: {
#ifdef VERSION_SCPS_15096
        Vec step = self->velocity;
#else
        Vec step = Scale(self->velocity, 59.94f / game_pictureRate);
#endif
        Subject *subject = self->slots[self->current].subject;
        self->target = subject->pos;
        self->eye = Add((Vec)subject->pos, Scale(step, 10.0f));
        break;
    }
    case 2: {
#ifdef VERSION_SCPS_15096
        Vec step = self->velocity;
#else
        Vec step = Scale(self->velocity, 59.94f / game_pictureRate);
#endif
        Subject *subject = self->slots[self->current].subject;
        self->target = subject->pos;
        self->eye = Sub((Vec)subject->pos, Scale(step, 10.0f));
        break;
    }
    case 3:
        self->target = self->slots[self->current].subject->pos;
        break;
    case 4:
        if (task) task->methods->run(task);
        break;
    }

    /* matching device: read the target before the call so that the eye is loaded first. */
    s128 target = self->target;
    SceneCamera_lookAt(D_0064943C, (s128)self->eye, target, Negate(UnitY()), 0.0f);
}
