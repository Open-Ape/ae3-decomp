#include "common.h"

typedef struct Entry Entry;
typedef struct Manager Manager;
struct Entry { s32 (**vt)(Entry *); };
struct Manager { Entry *(**vt)(Manager *, s128); };
typedef struct { u8 pad[0x128], disabled, active, seen; } boss_BGMCtrl;
extern s128 D_006BDB60;
int getPlayer(void);
void func_00203340(void);
void func_00203374(void);

void boss_BGMCtrl_doPreDraw(boss_BGMCtrl *self)
{
    if (!self->disabled) {
        Manager *m = (Manager *)getPlayer();
        Entry *e = m->vt[2](m, D_006BDB60);
        if (self->seen == 1 || e->vt[0](e) == 0x2B) {
            func_00203340();
            self->active = 0;
        } else if (!self->active) {
            func_00203374();
            self->active = 1;
        }
        self->seen = 1;
    }
}
