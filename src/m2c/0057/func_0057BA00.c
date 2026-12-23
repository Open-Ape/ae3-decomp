#include "dropped_gadget.h"

typedef struct Handler Handler;
typedef struct Manager Manager;

/* Virtual slots inferred from the two calls. */
struct Handler {
    struct {
        void *pad[11];
        s32 (*find)(Handler *, s32 gadget, s128 *second, s128 *position);
    } *vt;
};
struct Manager {
    struct {
        void *pad[2];
        Handler *(*find)(Manager *, s128);
    } *vt;
};

extern s32 D_00647B80;
extern s128 D_00708940;
s32 func_0021D898(s32, s128);
Manager *func_00221644(void);

/* Looks a gadget up, unless this has been done already. */
void func_0057BA00(DroppedGadget *self)
{
    if (!self->known) {
        self->lies = 0;
        self->known = 1;
        if (!self->waits) {
            Manager *manager = func_00221644();
            Handler *handler = manager->vt->find(manager, D_00708940);
            if (handler != NULL) {
                if ((u8)handler->vt->find(handler, self->gadget, &self->unk20, &self->position))
                    self->lies = func_0021D898(D_00647B80, self->position);
            }
        }
    }
}
