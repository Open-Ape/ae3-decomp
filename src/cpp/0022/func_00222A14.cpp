#include "common.h"

struct Model;
/* Names in this file are inferred. */
struct Part {
    u8 pad0[0x23];
    u8 field23;
    u8 pad24[4];
    f32 field28, field2C, field30;
    u8 pad34[8];
    u8 field3C;
    u8 pad3D[0x4B];
    Model *model;
};
struct Page;
struct Entry {
    const char *name;
    f32 field4, field8;
    u8 padC[8];
};
struct Screen {
    u8 pad0[0xC];
    Page *page;
    u8 pad10[0x1C];
    Entry *entries;
    s32 count;
};

extern "C" {
extern s32 D_00649910;
extern char D_006E4EB0[], D_006E4EC0[], D_006E4ED0[], D_006E4FF8[], D_006E5048[], D_006E5058[], D_006E5068[];
Part *func_002A8FFC(void *, const char *);
Part *func_002A91D8(void *, const char *);
void func_002A88C0(Part *, const char *, s32);
void func_002A8930(Part *, s32);
void func_002A8988(Part *, f32, f32, f32);
void func_002A89A0(Part *, const char *, f32);
void func_0038E364(Model *, s32);
void func_0038F560(Model *, f32);

void func_00222A14(Screen *self, s32 value)
{
    for (s32 i = 0; i < self->count; i++) {
        Part *part = func_002A8FFC(&self->page, self->entries[i].name);
        if (part) {
            func_002A8930(part, 1);
            f32 size = self->entries[i].field4;
            if (size == 2.0f && D_00649910) size = 3.0f;
            func_002A89A0(part, D_006E4EC0, size);
            func_002A89A0(part, D_006E4ED0, size);
            part->field30 = part->field28 = self->entries[i].field8;
            part->field2C = 0.5f;
            func_002A8988(part, 0.4f, 0.4f, 0.4f);
            func_0038E364(part->model, 7);
            func_002A88C0(part, D_006E4EB0, 0);
        }
    }
    Part *part = func_002A8FFC(&self->page, D_006E5048);
    if (part) {
        func_0038F560(part->model, value);
        func_0038E364(part->model, 3);
        part->field23 = 0;
        func_002A8930(part, 1);
    }
    part = func_002A91D8(&self->page, D_006E4FF8);
    if (part) part->field3C = 1;
    part = func_002A91D8(&self->page, D_006E5058);
    if (part) part->field3C = 1;
    part = func_002A8FFC(&self->page, D_006E5068);
    if (part) func_002A8930(part, 1);
}
}
