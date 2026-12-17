#include "common.h"

typedef struct {
    u8 pad[8];
    s32 count;
    u8 data[4];
} Registry;

typedef struct {
    void *child;
    u8 pad[0xC];
    f32 field10;
    void *field14;
    f32 field18;
    s32 field1C;
    u8 pad20[0xC];
    u8 *data;
} Object;

extern Registry D_00772900;
void *_Znwj(u32);
void func_001EAB7C(void *);

void func_001EAE78(Object *self)
{
    /* matching device: reserve the unused part of the stack frame. */
    u8 scratch[32];
    void *child;
    Registry *registry = &D_00772900;

    self->field10 = 0.0f;
    self->data = registry->data;
    registry->count++;
    self->field14 = NULL;
    self->field18 = 0.0f;
    self->field1C = 0;
    child = _Znwj(20);
    func_001EAB7C(child);
    self->child = child;
}
