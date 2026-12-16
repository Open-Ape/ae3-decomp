#include "common.h"

struct Group {
    void *data;
    s32 a, b, c, d, e, f;
    Group() { data = 0; b = 0; a = 0; c = 0; d = 0; e = 0; }
};
struct Ui {
    Group *group;
    s32 pad;
    s32 handles[8];
    s32 index;
    f32 speed;
};
extern "C" {
void func_0038D280(Group *);
void func_0038D2DC(Group *, void *);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038E0F4(Group *, s32);
s32 func_0038E4BC(Group *, const char *);
void *func_0038FCC4(void *, const char *, const char *, const char *);
extern void *D_006A3320;
extern const char D_006F8650[];
extern const char D_006F8660[];
extern const char D_006F8D28[];
extern const char D_006F8D30[];
extern const char D_006F8D40[];
extern const char D_006F8D50[];
extern const char D_006F8D60[];
extern const char D_006F8D70[];
extern const char D_006F8D78[];
extern const char D_006F8D88[];
extern const char D_006F8D98[];
}

extern "C" void func_005410E0(Ui *self)
{
    Group *g = new Group;
    self->group = g;
    if (!D_006A3320)
        D_006A3320 = ::operator new(1);
    func_0038D2DC(g, func_0038FCC4(D_006A3320, D_006F8D28, D_006F8650, D_006F8660));
    func_0038D610(g, 15);
    func_0038DA5C(self->group, 12);
    func_0038E0F4(self->group, 5);
    func_0038D280(self->group);
    self->handles[0] = func_0038E4BC(self->group, D_006F8D30);
    self->handles[1] = func_0038E4BC(self->group, D_006F8D40);
    self->handles[2] = func_0038E4BC(self->group, D_006F8D50);
    self->handles[3] = func_0038E4BC(self->group, D_006F8D60);
    self->handles[4] = func_0038E4BC(self->group, D_006F8D70);
    self->handles[5] = func_0038E4BC(self->group, D_006F8D78);
    self->handles[6] = func_0038E4BC(self->group, D_006F8D88);
    self->handles[7] = func_0038E4BC(self->group, D_006F8D98);
    self->index = 0;
    self->speed = 1.0f;
}
