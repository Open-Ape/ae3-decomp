/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "game/entity/RAfterCamEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

typedef simd::Octaword Name;

typedef RAfterCamEntitySettings Settings;

struct Rows {
    u128 x, y, z, w;
};

extern "C" {
extern const char RAfterCamEntity_vtable[]; /* the object's virtual table */
extern const char D_006B6CC8[]; /* the callback's virtual table */
void Entity_construct_base(void *, const char *, s32, const Settings *, s32);
void *func_0025F0CC(void);
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(void *, s32);
void Timer_set(void *, f32);
void func_0037D5C0(void *);
void func_00441F40(void *);
}
void *operator new(__SIZE_TYPE__) throw();

struct Timer {
    f32 value;
    Timer(f32 v) { Timer_set(this, v); }
};

struct Path {
    s32 handle;
};

static inline Rows Identity()
{
    Rows m;
    func_00441F40(&m);
    v2di zero = (v2di)(__int128_t)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud((v2di)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return m;
}

/* The constructor of the object named "RAfterCam": default state, a timer of 100 and its named path. */
extern "C" void RAfterCamEntity_construct(RAfterCamEntity *self, const Settings *settings)
{
    Entity_construct_base(self, "RAfterCam", sizeof(RAfterCamEntity), settings, 5);
    *(const char **)self = RAfterCamEntity_vtable;
    self->settings = *settings;
    Timer_set(&self->touchTime, 0.0f);
    self->on = 0;
    self->cameraMade = 0;
    self->camera = 0;
    func_0037D5C0(self->messages);
    self->path = 0;
    *(Rows *)self->matrix = Identity();
    self->comment = D_006B6CC8;
    self->commentOwner = self;
    self->touchTime = Timer(100.0f).value;
    s32 handle = func_0025F14C(func_0025F0CC(), &self->settings.path);
    Path *path = (Path *)operator new(sizeof(Path));
    func_0025F5DC(path, handle);
    self->path = path;
}
