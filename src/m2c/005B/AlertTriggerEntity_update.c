#include "common.h"

typedef struct Sub Sub;
typedef struct {
    void (*set)(Sub *, s32);
} SubVtbl;
struct Sub {
    SubVtbl *vt;
};

typedef struct {
    u8 pad0[0x80];
    Sub sub;
} AlertTriggerEntity;

s32 func_00207F84(AlertTriggerEntity *);
s32 func_002EB150(void);

void AlertTriggerEntity_update(AlertTriggerEntity *self)
{
    if (func_00207F84(self)) {
        if (func_002EB150() == 2 || func_002EB150() == 3) {
            self->sub.vt->set(&self->sub, 1);
        } else {
            self->sub.vt->set(&self->sub, 0);
        }
    }
}
