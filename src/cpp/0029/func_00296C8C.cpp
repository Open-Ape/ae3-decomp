#include "common.h"

/* Layouts inferred from the widget lookup, panel fields and byte accesses. */
struct Key { s128 lo, hi; };
struct Widget { u8 pad[0x88]; void *anim; };
struct Parent { u8 pad[0x114]; void *manager; };
struct Panel {
    s32 field0, count;
    u8 pad8[12];
    s32 kind, first;
    u8 pad1C[0x44];
    Parent *parent;
    u8 pad64[0xD4];
    const char *name;
};

/* Layout inferred from the counter tests and the panel flag lookup at 0x306. */
struct SelectionState {
    s32 field0, count;
    f32 field8;
    u8 padC[8];
    f32 field14, field18;
    u8 pad1C[0x34];
    s32 mode;
    u8 pad54[0x34];
    s32 x, y, field90, maxX, maxY;
    u8 pad9C[0x26A];
    u8 flags[];
};

extern "C" {
extern SelectionState D_00649910;
Key Octaword_fromText(const char *);
Widget *func_002A8F60(void *, const Key &);
s32 sprintf(char *, const char *, ...);
s32 func_0038E408(void *, const char *);
void func_0038DA38(void *, s32, s32);
void func_0038DAC8(void *, s32, s32);
/* The call sets a1 to the part name and f12 to the scalar. */
void func_002A89A0(Widget *, const char *, f32);
void func_0038DEB0(void *, s32, u8, f32, f32, f32);

void func_00296C8C(Panel *self)
{
    void *manager = self->parent->manager;
    Widget *widget = func_002A8F60(manager, Octaword_fromText(self->name));
    for (int i = 0; i < 50; ++i) {
        char name[64];
        sprintf(name, "p%02d", i + 1);
        int id = func_0038E408(widget->anim, name);
        if (id < 0)
            continue;
        if (i < self->count) {
            int index = self->first + i;
            /* matching device: finish the index before adding the state address. */
            asm("" : "+r"(index));
            if (D_00649910.flags[index])
                func_0038DA38(widget->anim, id, 4);
            else if (((self->kind ^ 7) | (i ^ 29)) == 0)
                func_002A89A0(widget, "p30", 1.0f);
            else
                func_0038DAC8(widget->anim, id, 4);
            func_0038DEB0(widget->anim, id, 1, 1.0f, 1.0f, 1.0f);
        } else {
            func_0038DEB0(widget->anim, id, 1, 0.5f, 0.5f, 0.5f);
        }
    }
}
}
