#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
};
struct Matrix { s128 row[4]; };
struct Owner {
    void *model;
    u8 pad[0x10 - 4];
    Matrix matrix;
    u8 tail[0xE4 - 0x50];
    s32 index;
};
extern "C" s32 Puppet_findNode(void *, const Name &, s32);
extern "C" Matrix *Puppet_getLocalMatrices(void *);

/* With a puppet bound, saves the named pitch node and its local pose or disables aiming if lookup fails. */
extern "C" void enemy_CameraLook_bindPitchNode(Owner *self, const char *name)
{
    if (self->model) {
        self->index = Puppet_findNode(self->model, Name(name), 0);
        if (self->index < 0)
            self->model = 0;
        else {
            Matrix *base = Puppet_getLocalMatrices(self->model);
            self->matrix = base[self->index];
        }
    }
}
