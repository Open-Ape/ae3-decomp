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

s32 stage_isSnakeGame(AlertTriggerEntity *);
s32 mgsStage_getAlertState(void);

void AlertTriggerEntity_update(AlertTriggerEntity *self)
{
    if (stage_isSnakeGame(self)) {
        if (mgsStage_getAlertState() == 2 || mgsStage_getAlertState() == 3) {
            self->sub.vt->set(&self->sub, 1);
        } else {
            self->sub.vt->set(&self->sub, 0);
        }
    }
}
