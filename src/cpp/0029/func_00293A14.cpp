#include "common.h"

// Constructor kept twice by retail: base-object copy (C2) at 0x00293A14, complete-object copy (C1) at 0x00293C60.

struct Header { u8 pad[8]; f32 end; };
struct Model { Header *head; };
struct Item {
    u8 pad[0x2C];
    f32 start, end;
    u8 pad34[8];
    bool f3C;
    u8 pad3D[0x4B];
    Model *model;
    void reset() {
        f32 last = model->head->end - 1.f;
        start = 1.f;
        end = last;
    }
};
struct Page { s32 pad; void *slots; };
struct Host { u8 pad[0x114]; Page *page; };
struct Sprite { u8 pad[0x14]; s32 width, height; };

extern "C" {
extern char D_006AFF98[], D_006F0B08[], D_006F0B18[], D_006F0B30[], D_006F0AD0[], D_006F0B48[], D_006F0A88[];
extern char D_006F0B68[];
void func_0052A338(void *, Host *, s32, s32, s32);
char *strcpy(char *, const char *);
Item *func_002A8FFC(Page *, const char *);
void func_002A8930(Item *, s32);
void func_0038D9CC(Model *, s32);
Item *func_002A91D8(Page *, const char *);
s32 func_00292FBC(s32, s32);
void func_002A89E8(Item *, s32);
void func_002A81D4(void *, s32);
void **func_00252E1C();
int func_00252C18(void **);
s32 func_00252C70(void **, const char *, s32, s32, s32, s32);
void func_00252CF0(void **, s32);
Sprite *func_00252D10(void **, s32);
void func_00252D28(void **, s32, s32, s32, s32);
}

struct B_00293A14 {
    void *vtable;
    u8 pad04[0x14];
    char name[0x128];
    s32 f140, f144, sprite, f14C, f150;
    u8 pad154[8];
    bool f15C, f15D, f15E;
    f32 f160, f164, f168;
    s32 f16C;
    f32 f170;
    bool f174;
    f32 f178, f17C, f180;
    s32 f184;
    f32 f188;
    bool f18C;
    B_00293A14(const char *, s32, s32, s32, Host *);
};

B_00293A14::B_00293A14(const char *label, s32 a, s32 b, s32 c, Host *owner)
{
    f32 zero = 0;
    func_0052A338(this, owner, a, b, c);
    vtable = D_006AFF98;
    f140 = 0;
    f144 = 0;
    f160 = zero;
    f164 = zero;
    f168 = zero;
    f16C = 0;
    f170 = zero;
    f174 = false;
    f178 = zero;
    f17C = zero;
    f180 = zero;
    f184 = 0;
    f188 = zero;
    f18C = false;
    strcpy(name, label);
    Page *page = owner->page;
    f15C = false;
    f15D = false;
    Item *part = func_002A8FFC(page, D_006F0B08);
    func_002A8930(part, 0);
    part->reset();
    func_0038D9CC(part->model, 0x80000);
    func_002A91D8(page, D_006F0B18);
    func_002A91D8(page, D_006F0B30)->end = zero;
    func_002A91D8(page, D_006F0AD0);
    func_002A91D8(page, D_006F0B48);
    if (func_00292FBC(a, b) >= 2) {
        part = func_002A91D8(page, D_006F0A88);
        func_002A89E8(part, 0);
        part->f3C = true;
    }
    func_002A81D4(page->slots, 0);
    void **manager = func_00252E1C();
    sprite = func_00252C70(manager, D_006F0B68, func_00252C18(manager), 0x40, -1, -1);
    func_00252CF0(manager, 1);
    Sprite *info = func_00252D10(manager, sprite);
    func_00252D28(manager, sprite, info->width, 2, info->height);
    f14C = -1;
    f150 = -1;
    f17C = 0.0035999995f;
    f15E = false;
    f160 = 1.f;
    f178 = zero;
    f164 = 0.1f;
    f180 = zero;
    f168 = 1.f;
}
