/* matching device: -mvu0-use-vf1-vf31 enables vector addition and vf0 stores. */
#include "game/entity/ChopCameraEntity.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 provides the homogeneous origin. */
register Vec origin asm("vf0");

struct NameHalf { char data[16]; } __attribute__((aligned(16)));
struct Name { NameHalf lo, hi; };
/* matching device: the settings in the parts that are copied one by one. */
struct SettingsParts {
    Name key;
    struct { s128 data[5]; } rest;
};
struct Model { void *vt; u8 pad[0x9C]; u8 entry[0x80]; };
struct ChopCameraEntityView {
    void *vt;
    ChopCameraEntity *owner;
    bool enabled;
    s128 pos, offset;
    SettingsParts settings;
};

extern "C" {
extern char D_00717380[], D_00717390[];
extern char ChopCameraEntity_vtable[], ChopCamera_vtable[], ChopCameraProcess_vtable[], DefaultCameraProcess_vtable[];
void Entity_construct_base(ChopCameraEntity *, const char *, u32, const Name &, s32);
void MessagePipe_construct(void *);
void Camera_construct_base(Model *, const Name &);
void EntityTransform_construct(void *);
void cameras_add(Model *);
void vector_pushBack_ChopCameraProcess(ChopCameraEntityView ***, ChopCameraEntityView *const &);
s128 simd_Vector_make(f32, f32, f32, f32);
void _ZSt20__throw_out_of_rangePKc(const char *);
}

extern "C" void ChopCameraEntity_construct(ChopCameraEntity *self, const ChopCameraEntitySettings &settings)
{
    /* matching device: reserve the first quadword ahead of the name copy. */
    struct { s128 scratch; Name name; ChopCameraEntityView *slot; s128 base; } work;
    Entity_construct_base(self, D_00717380, sizeof(ChopCameraEntity), (const Name &)settings.name, 5);
    *(void **)self = ChopCameraEntity_vtable;
    self->settings = settings;
    self->active = false;
    self->frames = 0;
    MessagePipe_construct(self->messages);
    self->views = 0;
    self->viewsEnd = 0;
    self->viewsLimit = 0;

    Model *model = (Model *)::operator new(sizeof(Model));
    work.name = *(Name *)&self->settings.name;
    Camera_construct_base(model, work.name);
    model->vt = ChopCamera_vtable;
    EntityTransform_construct(model->entry);
    self->camera = model;
    cameras_add(model);

    for (int i = 0; i < 10; ++i) {
        work.slot = 0;
        vector_pushBack_ChopCameraProcess(&self->views, work.slot);
    }

    ChopCameraEntityView *item = (ChopCameraEntityView *)::operator new(sizeof(ChopCameraEntityView));
    item->owner = self;
    f32 x = 0.0f;
    f32 y;
    item->vt = ChopCameraProcess_vtable;
    item->enabled = true;
    /* matching device: copy zero to Y and store the origin through the saved item pointer. */
    asm("mov.s %1,%3\n\tsqc2 vf0,16(%0)"
        : "+r"(item), "=f"(y), "=m"(item->pos) : "f"(x));
    work.base = (s128)origin;
    Vec delta = (Vec)simd_Vector_make(x, y, 1.0f, 1.0f);
    /* matching device: move the offset to the vector unit before loading the origin. */
    asm("" : "+j"(delta) : "m"(((Name *)&self->settings.name)->lo));
    /* matching device: keep the origin in vf2 across the name copy. */
    register Vec start asm("vf2") = (Vec)work.base;
    item->settings.key.lo = ((Name *)&self->settings.name)->lo;
    item->offset = (s128)__builtin_mips5900_vadd(15, start, delta, start);
    item->settings.key.hi = ((Name *)&self->settings.name)->hi;
    item->settings.rest = ((SettingsParts *)&self->settings)->rest;
    item->vt = DefaultCameraProcess_vtable;
    if (self->viewsEnd - self->views == 0)
        _ZSt20__throw_out_of_rangePKc(D_00717390);
    self->views[0] = item;
}
