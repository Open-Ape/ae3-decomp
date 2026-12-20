#include "common.h"

struct Widget {
    u8 pad[0x74];
    u32 colors[4];

    void setColor(u32 color)
    {
        colors[0] = color;
        colors[1] = color;
        colors[2] = color;
        colors[3] = color;
    }
};

/* The two panels each have three secondary widgets and five rows of four. */
struct Panel {
    u8 pad[0x8CC];
    Widget *items[10][4];
    Widget *main[2];
    Widget *sub[6];
};

extern "C" void func_00258758(Widget *, s32);

extern "C" void func_001FA1E0(Panel *self, s32 left, s32 right)
{
    u8 enabled[2] = {(u8)left, (u8)right};
    for (int i = 0; i < 2; ++i) {
        if (enabled[i]) {
            self->main[i]->setColor(0x80808080);
            for (int j = 0; j < 3; ++j)
                self->sub[i * 3 + j]->setColor(0x80808080);
            for (int j = 0; j < 5; ++j) {
                for (int k = 0; k < 4; ++k) {
                    if (k < 2)
                        func_00258758(self->items[i * 5 + j][k], 1);
                    else
                        func_00258758(self->items[i * 5 + j][k], 0);
                }
            }
        } else {
            self->main[i]->setColor(0x40808080);
            for (int j = 0; j < 3; ++j)
                self->sub[i * 3 + j]->setColor(0x40808080);
            for (int j = 0; j < 5; ++j)
                for (int k = 0; k < 4; ++k)
                    func_00258758(self->items[i * 5 + j][k], 0);
        }
    }
}
