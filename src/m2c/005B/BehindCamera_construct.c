#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void Camera_construct_base(void *, Name *);
void EntityTransform_construct(void *);

extern u8 BehindCamera_vtable[];

typedef struct {
    void *vtable;
    u8 pad[0x9C];
    u8 member[1];
} Object;

/* Makes the camera that a BehindCamera object of a stage moves behind the player. */
void BehindCamera_construct(Object *self, Name *name)
{
    Name copy = *name;
    Camera_construct_base(self, &copy);
    self->vtable = BehindCamera_vtable;
    EntityTransform_construct(self->member);
}
