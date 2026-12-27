#include "common.h"

typedef struct {
    s32 p0;
    s32 p4;
    u8 pad8[0xC];
    u8 b14;
    u8 pad15[3];
} Ent_1ACC0C;

typedef struct {
    Ent_1ACC0C ent[2];
    s32 mode;
    s32 p34;
    s32 p38;
    s32 p3C;
    s32 cur;
    s32 pending;
} Obj_1ACC0C;

extern void Ipicture_update(Ent_1ACC0C *);
extern void Puppet_replaceTextureNumber(s32, s32, s32);

/* Updates both pictures and applies a ready decoded texture in mode zero or the subcamera texture in mode one. */
void enemy_MonkeyRobotDisplay_update(Obj_1ACC0C *self)
{
    Ipicture_update(&self->ent[0]);
    Ipicture_update(&self->ent[1]);
    switch (self->mode) {
    case 0:
        if (self->pending != 0) {
            Ent_1ACC0C *e = &self->ent[self->cur];
            if (e->p0 != 0 && e->b14 != 0) {
                Puppet_replaceTextureNumber(self->p34, self->p38, e->p4);
                self->pending = 0;
            }
        }
        break;
    case 1:
        Puppet_replaceTextureNumber(self->p34, self->p38, self->p3C);
        break;
    }
}
