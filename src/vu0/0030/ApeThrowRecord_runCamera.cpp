#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
struct Step {
    virtual void enter();
    virtual void finish();
};
struct Obj;
struct Vector {
    Vec value;
    Vector(Vec v) : value(v) {}
    ~Vector() {}
    operator u128() const { return (u128)value; }
};
struct State {
    u8 pad[0x740];
    u128 keys[2];
};
extern "C" {
extern Obj *D_0064943C;
s32 Task_getStep(void *);
void SceneCamera_lookAt(Obj *, u128, u128, u128, f32) throw();
}

/* Task that points the camera of the record screen each frame from the fixed place at +740 to the fixed target at +750. */
extern "C" void ApeThrowRecord_runCamera(State *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0:
        break;
    case 1:
        if (step)
            step->finish();
        break;
    }
    Vec up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    Vec zero = __builtin_mips5900_vsub(15, vz, vz, zero);
    Vec down = __builtin_mips5900_vsub(15, zero, up, zero);
    u128 second = self->keys[1];
    u128 first = self->keys[0];
    SceneCamera_lookAt(D_0064943C, first, second, Vector(down), 0.0f);
}
