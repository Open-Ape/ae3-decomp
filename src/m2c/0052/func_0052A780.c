#include "common.h"

/* Layouts inferred from the allocation sizes, field accesses and virtual calls. */
typedef struct Panel Panel;
typedef struct {
    void (*slot[10])(Panel *);
} PanelVtable;

struct Panel {
    PanelVtable *vt;
    void *data;
    s32 count;
    u8 pad0C[0x104];
    u8 done;
    u8 pad111[0x2F];
    s32 limit;
    u8 pad144[0x6C];
    char control[0x10];
};

typedef struct {
    u8 pad[5];
    _Bool active;
    u8 pad06[2];
    Panel *panel;
    s32 kind;
    s32 unknown;
    s32 started;
} Screen;

void *_Znwj(u32);
void func_0052B048(void *);
void func_0052C23C(void *);
void func_003885BC(char *);
void func_00292F04(s32);
extern PanelVtable D_006B0068, D_006B0038, D_006B0098;
extern char D_006920C0[], D_00692078[], D_00692030[];

void func_0052A780(Screen *self)
{
    Panel *panel;

    if (!self->active)
        return;
    if (!self->started) {
        s32 kind = self->kind;
        self->started = 1;
        switch (kind) {
        case 0:
            panel = _Znwj(0x1C0);
            func_0052B048(panel);
            panel->vt = &D_006B0068;
            func_003885BC(panel->control);
            *(_Bool *)&panel->control[4] = 0;
            panel->data = D_006920C0;
            panel->count = 9;
            panel->limit = 3;
            self->panel = panel;
            break;
        case 3:
            panel = _Znwj(0x320);
            func_0052C23C(panel);
            self->panel = panel;
            break;
        case 2:
            panel = _Znwj(0x1C0);
            func_0052B048(panel);
            panel->vt = &D_006B0038;
            func_003885BC(panel->control + 4);
            *(_Bool *)&panel->control[8] = 0;
            panel->data = D_00692078;
            panel->count = 3;
            panel->limit = 12;
            self->panel = panel;
            break;
        case 1:
            panel = _Znwj(0x1C0);
            func_0052B048(panel);
            panel->vt = &D_006B0098;
            func_003885BC(panel->control + 4);
            panel->limit = 0;
            panel->count = 3;
            *(_Bool *)&panel->control[8] = 0;
            panel->data = D_00692030;
#ifndef VERSION_SCPS_15096
            func_00292F04(0);
#endif
            self->panel = panel;
            break;
        }
        self->panel->vt->slot[1](self->panel);
    } else if (self->panel) {
        self->panel->vt->slot[3](self->panel);
        Panel *current = self->panel;
        if (current->done) {
            PanelVtable *table = current->vt;
            self->active = 0;
            self->started = 0;
            table->slot[2](current);
            if (self->panel)
                self->panel->vt->slot[9](self->panel);
            self->panel = NULL;
        }
    }
}
