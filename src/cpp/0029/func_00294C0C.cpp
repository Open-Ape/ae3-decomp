#include "common.h"

// Constructor kept twice by retail: base-object copy (C2) at 0x00294C0C, complete-object copy (C1) at 0x00294E58.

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
extern char D_006AFF80[], D_006F0AC0[], D_006F0BB8[], D_006F0B30[], D_006F0A88[];
extern u8 D_006354D0;
extern s32 D_006354CC;
#ifdef VERSION_SCPS_15096
extern const s8 D_006F1400[]; /* read-only, so that the load may move ahead of the stores before it */
#else
extern s8 D_006F1400[], D_006F1418[];
#endif
extern char D_006F0B68[];
void func_0052A338(void *, Host *, s32, s32, s32);
char *strcpy(char *, const char *);
void func_002A8930(Item *, s32);
void func_0038D9CC(Model *, s32);
Item *func_002A91D8(Page *, const char *);
void func_002A89E8(Item *, s32);
void func_002A81D4(void *, s32);
void **func_00252E1C();
int func_00252C18(void **);
s32 func_00252C70(void **, const char *, s32, s32, s32, s32);
void func_00252CF0(void **, s32);
Sprite *func_00252D10(void **, s32);
void func_00252D28(void **, s32, s32, s32, s32);
}

struct B_00294C0C {
    void *vtable;
    u8 pad04[0x14];
    char name[0x128];
    s32 f140, f144, sprite, f14C, f150;
    bool f154, f155;
    u8 pad156[0xA];
    s32 f160, count;
    f32 f168, f16C, f170;
    s32 f174;
    f32 f178;
    bool f17C;
    B_00294C0C(const char *, s32, s32, s32, Host *);
};

B_00294C0C::B_00294C0C(const char *label, s32 a, s32 b, s32 kind, Host *owner)
{
    f32 zero = 0;
    func_0052A338(this, owner, a, b, kind);
    vtable = D_006AFF80;
    f140 = 0;
    f144 = 0;
    f168 = zero;
    f16C = zero;
    f170 = zero;
    f174 = 0;
    f178 = zero;
    f17C = false;
    strcpy(name, label);
    Page *page = owner->page;
    f154 = false;
    f155 = false;
    f168 = 0.4f;
    f16C = 0.05f;
    f170 = 0.4f;
    Item *part = func_002A91D8(page, D_006F0AC0);
    if (part) {
        func_002A8930(part, 0);
        func_002A89E8(part, 6);
        func_0038D9CC(part->model, 0x80000);
    }
    func_002A91D8(page, D_006F0BB8);
    part = func_002A91D8(page, D_006F0B30);
    if (part)
        part->end = zero;
    func_002A81D4(page->slots, 0);
    void **manager = func_00252E1C();
    sprite = func_00252C70(manager, D_006F0B68, func_00252C18(manager), 0x40, -1, -1);
    func_00252CF0(manager, 1);
    Sprite *info = func_00252D10(manager, sprite);
    func_00252D28(manager, sprite, info->width, 2, info->height);
    f160 = 0;
    f14C = -1;
    f150 = -1;
#ifdef VERSION_SCPS_15096
    count = D_006F1400[kind];
#else
    if (D_006354D0 || D_006354CC == 2)
        count = D_006F1418[kind];
    else
        count = D_006F1400[kind];
#endif
    if (count >= 2) {
        part = func_002A91D8(page, D_006F0A88);
        if (part) {
            func_002A89E8(part, 0);
            part->f3C = true;
#ifndef VERSION_SCPS_15096
            func_002A8930(part, 0);
#endif
        }
    }
}
