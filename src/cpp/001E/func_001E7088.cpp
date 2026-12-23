#include "text_panel.h"

struct PartList { s32 *first, *end; };
struct Document { u8 pad[0x14]; PartList *parts; };
extern "C" {
Document *func_003704E8(s32);
void func_001E5CF0(TextLabel *, u32);
bool func_001E68B4(TextLabel *);
void func_001E703C(TextLabel *);
}

/* One step of a text with commands: begins its next part, shows it, or counts the frames after the last part. */
extern "C" void func_001E7088(TextLabel *self)
{
    TextPanel *panel = self->panel;
    switch (panel->state) {
    case 0:
        if (panel->style.source == 1) {
            PartList *parts = func_003704E8(panel->document)->parts;
            if (panel->part < (u32)(parts->end - parts->first)) {
                func_001E5CF0(self, self->panel->part);
                self->panel->state = 1;
            } else {
                self->panel->state = 2;
            }
        } else if (panel->style.source == 3) {
            if (panel->part < panel->partCount) {
                func_001E5CF0(self, panel->part);
                self->panel->state = 1;
            } else {
                panel->state = 2;
            }
        }
        break;
    case 1:
        do {
            if (func_001E68B4(self))
                func_001E703C(self);
        } while (self->panel->hurries);
        break;
    case 2:
        panel->ended = true;
        ++self->framesAfterEnd;
        break;
    }
}
