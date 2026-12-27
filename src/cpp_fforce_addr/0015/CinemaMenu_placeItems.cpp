#include "common.h"

/* Ten 32-byte entries are followed by a count and the entry indices in display order. */
struct Entry {
    void *model;
    f32 x;
    f32 unk8;
    f32 scale;
    u8 pad10[16];
};
struct Menu {
    Entry entries[10];
    s32 count;
    s32 items[10];
    s32 selected;
};

/* The indices and the x positions are reached from a base four bytes into the menu. */
struct Row {
    f32 x;
    u8 pad4[28];
};
struct Part {
    Row rows[10];
    s32 items[10];
};

/* Position and scale by distance from the selected item, which is at index 10. */
struct Setting {
    f32 x, scale;
};

static inline Part *part(Menu *self) { return (Part *)((u8 *)self + 4); }

extern "C" {
extern const Setting D_00633DF8[];
/* matching device: the item model is passed untyped; the definitions take a pointer to a pointer. */
void Layout_setOffset(void *, f32, f32);
void Layout_setGrowPoint(void *, f32, f32);
void Layout_setPictureScale(void *, s32, f32, f32);

/* Places and scales every item around the selected one. */
void CinemaMenu_placeItems(Menu *self, s32 selected)
{
    for (s32 i = 0; i < self->count; ++i) {
        s32 offset = 10 + i - selected;
        const Setting *setting = &D_00633DF8[offset];
        Layout_setOffset(self->entries[part(self)->items[i]].model, setting->x, -0.2f);
        Layout_setGrowPoint(self->entries[part(self)->items[i]].model, 0.5f, 1.0f);
        Layout_setPictureScale(self->entries[part(self)->items[i]].model, 0, setting->scale, setting->scale);
        s32 item = part(self)->items[i];
        part(self)->rows[item].x = setting->x;
        self->entries[item].scale = setting->scale;
    }
    self->selected = selected;
}
}
