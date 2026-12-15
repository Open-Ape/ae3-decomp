#include "common.h"

struct Menu { void *head; };
struct Entry {
    void *table;
    void *label;
    u8 *flag;
    u32 pad;
};

extern "C" {
void func_0015DB9C(Menu *);
void func_0015DC68(Menu *, Entry *);
void func_0015DC24(Menu *);
void *func_0015C1E8();
void func_0015C098(void *, s32, s32, s32, s32, Menu *);
void func_0015C07C(void *, void *);
void func_0015C0B4(void *, const char *);
extern u8 D_00697228[];
extern s32 *D_00697238;
extern s32 D_006A3638, D_006A3878, D_006A5B48, D_006A5B78, D_006A5C10, D_006B38E8;
extern char D_007118B8[];
extern char D_00711778[], D_00711790[], D_007117B0[], D_007117C0[];
extern char D_007117E0[], D_007117F8[], D_00711810[], D_00711830[];
extern char D_00711848[], D_00711858[], D_00711868[], D_00711888[];
extern char D_007118A0[];

void func_00347084() {
    struct {
        Entry first, title, options[9];
        void *callback;
        u8 pad[12];
        Menu menu;
    } frame;
    func_0015DB9C(&frame.menu);
    frame.first.label = D_00711778;
    frame.first.table = &D_006A5B78;
    func_0015DC68(&frame.menu, &frame.first);
    frame.first.table = &D_006A3638;
    frame.title.table = &D_006A3878;
    frame.title.label = D_00711790;
    func_0015DC68(&frame.menu, &frame.title);
    frame.title.table = &D_006A3638;
    frame.options[0].table = &D_006A5B48;
    frame.options[0].label = D_007117B0;
    frame.options[0].flag = &D_00697228[0];
    func_0015DC68(&frame.menu, &frame.options[0]);
    frame.options[0].table = &D_006A3638;
    frame.title.table = &D_006A3878;
    frame.title.label = D_007117C0;
    func_0015DC68(&frame.menu, &frame.title);
    frame.title.table = &D_006A3638;
    frame.options[1].table = &D_006A5B48;
    frame.options[1].label = D_007117E0;
    frame.options[1].flag = &D_00697228[1];
    func_0015DC68(&frame.menu, &frame.options[1]);
    frame.options[1].table = &D_006A3638;
    frame.options[2].table = &D_006A5B48;
    frame.options[2].label = D_007117F8;
    frame.options[2].flag = &D_00697228[2];
    func_0015DC68(&frame.menu, &frame.options[2]);
    frame.options[2].table = &D_006A3638;
    frame.title.table = &D_006A3878;
    frame.title.label = D_00711810;
    func_0015DC68(&frame.menu, &frame.title);
    frame.title.table = &D_006A3638;
    frame.options[3].table = &D_006A5B48;
    frame.options[3].label = D_00711830;
    frame.options[3].flag = &D_00697228[3];
    func_0015DC68(&frame.menu, &frame.options[3]);
    frame.options[3].table = &D_006A3638;
    frame.options[4].table = &D_006A5B48;
    frame.options[4].label = D_00711848;
    frame.options[4].flag = &D_00697228[4];
    func_0015DC68(&frame.menu, &frame.options[4]);
    frame.options[4].table = &D_006A3638;
    frame.options[5].table = &D_006A5B48;
    frame.options[5].label = D_00711858;
    frame.options[5].flag = &D_00697228[5];
    func_0015DC68(&frame.menu, &frame.options[5]);
    frame.options[5].table = &D_006A3638;
    frame.options[6].table = &D_006A5B48;
    frame.options[6].label = D_00711868;
    frame.options[6].flag = &D_00697228[6];
    func_0015DC68(&frame.menu, &frame.options[6]);
    frame.options[6].table = &D_006A3638;
    frame.options[7].table = &D_006A5B48;
    frame.options[7].label = D_00711888;
    frame.options[7].flag = &D_00697228[7];
    func_0015DC68(&frame.menu, &frame.options[7]);
    frame.options[7].table = &D_006A3638;
    frame.options[8].table = &D_006A5B48;
    frame.options[8].label = D_007118A0;
    frame.options[8].flag = &D_00697228[8];
    func_0015DC68(&frame.menu, &frame.options[8]);
    frame.options[8].table = &D_006A3638;
    func_0015C098(func_0015C1E8(), 20, 34, 200, 280, &frame.menu);
    void *owner = func_0015C1E8();
    frame.callback = &D_006B38E8;
    func_0015C07C(owner, &frame.callback);
    frame.callback = &D_006A5C10;
    func_0015C0B4(func_0015C1E8(), D_007118B8);
    D_00697238[1] = 1;
    func_0015DC24(&frame.menu);
}
}
