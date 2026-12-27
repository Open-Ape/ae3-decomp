#include "common.h"

struct Menu { void *head; };
struct Entry {
    void *table;
    void *label;
    u8 *flag;
    u32 pad;
};

extern "C" {
void _ZN14DebugMenuItemsC1Ev(Menu *);
void DebugMenuItems_add(Menu *, Entry *);
void DebugMenuItems_destruct(Menu *);
void *debugMenu_get();
void DebugMenu_push(void *, s32, s32, s32, s32, Menu *);
void DebugMenu_onWindowClose(void *, void *);
void DebugMenu_setTitle(void *, const char *);
extern u8 playerDebugShown[];
extern s32 *playerDebug;
extern s32 DebugMenuItem_vtable, DebugMenuItemTitle_vtable, DebugMenuItemBool_vtable, DebugMenuItemChoice_vtable, DebugMenuAction_vtable, PlayerDebugShapeMenu_vtable;
extern char D_007118B8[];
extern char D_00711778[], D_00711790[], D_007117B0[], D_007117C0[];
extern char D_007117E0[], D_007117F8[], D_00711810[], D_00711830[];
extern char D_00711848[], D_00711858[], D_00711868[], D_00711888[];
extern char D_007118A0[];

void playerDebug_openShapeMenu() {
    struct {
        Entry first, title, options[9];
        void *callback;
        u8 pad[12];
        Menu menu;
    } frame;
    _ZN14DebugMenuItemsC1Ev(&frame.menu);
    frame.first.label = D_00711778;
    frame.first.table = &DebugMenuItemChoice_vtable;
    DebugMenuItems_add(&frame.menu, &frame.first);
    frame.first.table = &DebugMenuItem_vtable;
    frame.title.table = &DebugMenuItemTitle_vtable;
    frame.title.label = D_00711790;
    DebugMenuItems_add(&frame.menu, &frame.title);
    frame.title.table = &DebugMenuItem_vtable;
    frame.options[0].table = &DebugMenuItemBool_vtable;
    frame.options[0].label = D_007117B0;
    frame.options[0].flag = &playerDebugShown[0];
    DebugMenuItems_add(&frame.menu, &frame.options[0]);
    frame.options[0].table = &DebugMenuItem_vtable;
    frame.title.table = &DebugMenuItemTitle_vtable;
    frame.title.label = D_007117C0;
    DebugMenuItems_add(&frame.menu, &frame.title);
    frame.title.table = &DebugMenuItem_vtable;
    frame.options[1].table = &DebugMenuItemBool_vtable;
    frame.options[1].label = D_007117E0;
    frame.options[1].flag = &playerDebugShown[1];
    DebugMenuItems_add(&frame.menu, &frame.options[1]);
    frame.options[1].table = &DebugMenuItem_vtable;
    frame.options[2].table = &DebugMenuItemBool_vtable;
    frame.options[2].label = D_007117F8;
    frame.options[2].flag = &playerDebugShown[2];
    DebugMenuItems_add(&frame.menu, &frame.options[2]);
    frame.options[2].table = &DebugMenuItem_vtable;
    frame.title.table = &DebugMenuItemTitle_vtable;
    frame.title.label = D_00711810;
    DebugMenuItems_add(&frame.menu, &frame.title);
    frame.title.table = &DebugMenuItem_vtable;
    frame.options[3].table = &DebugMenuItemBool_vtable;
    frame.options[3].label = D_00711830;
    frame.options[3].flag = &playerDebugShown[3];
    DebugMenuItems_add(&frame.menu, &frame.options[3]);
    frame.options[3].table = &DebugMenuItem_vtable;
    frame.options[4].table = &DebugMenuItemBool_vtable;
    frame.options[4].label = D_00711848;
    frame.options[4].flag = &playerDebugShown[4];
    DebugMenuItems_add(&frame.menu, &frame.options[4]);
    frame.options[4].table = &DebugMenuItem_vtable;
    frame.options[5].table = &DebugMenuItemBool_vtable;
    frame.options[5].label = D_00711858;
    frame.options[5].flag = &playerDebugShown[5];
    DebugMenuItems_add(&frame.menu, &frame.options[5]);
    frame.options[5].table = &DebugMenuItem_vtable;
    frame.options[6].table = &DebugMenuItemBool_vtable;
    frame.options[6].label = D_00711868;
    frame.options[6].flag = &playerDebugShown[6];
    DebugMenuItems_add(&frame.menu, &frame.options[6]);
    frame.options[6].table = &DebugMenuItem_vtable;
    frame.options[7].table = &DebugMenuItemBool_vtable;
    frame.options[7].label = D_00711888;
    frame.options[7].flag = &playerDebugShown[7];
    DebugMenuItems_add(&frame.menu, &frame.options[7]);
    frame.options[7].table = &DebugMenuItem_vtable;
    frame.options[8].table = &DebugMenuItemBool_vtable;
    frame.options[8].label = D_007118A0;
    frame.options[8].flag = &playerDebugShown[8];
    DebugMenuItems_add(&frame.menu, &frame.options[8]);
    frame.options[8].table = &DebugMenuItem_vtable;
    DebugMenu_push(debugMenu_get(), 20, 34, 200, 280, &frame.menu);
    void *owner = debugMenu_get();
    frame.callback = &PlayerDebugShapeMenu_vtable;
    DebugMenu_onWindowClose(owner, &frame.callback);
    frame.callback = &DebugMenuAction_vtable;
    DebugMenu_setTitle(debugMenu_get(), D_007118B8);
    playerDebug[1] = 1;
    DebugMenuItems_destruct(&frame.menu);
}
}
