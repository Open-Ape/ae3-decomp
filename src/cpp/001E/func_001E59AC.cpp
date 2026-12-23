#include "text_panel.h"

/* The Japanese version has this code inside func_001E53D8 and no separate function. */
#ifndef VERSION_SCPS_15096
extern "C" {
void *_Znwj(u32);
void func_001F0430(TextCommand *, s32);
void func_001F04BC(TextCommand *, Color);
s32 func_001DFE0C(s32);
void func_004CBD84(CommandList *, TextCommand **);
}

/* Adds a command that changes the color. */
extern "C" void func_001E59AC(TextLabel *self, s32 color)
{
    TextCommand *command = (TextCommand *)_Znwj(sizeof(TextCommand));
    func_001F0430(command, 4);
    TextCommand *ref = command;
    if (color == 0) {
        self->panel->colored = 0;
    } else {
        self->panel->colored = 1;
    }
    /* matching device: constrain the lifetime of the color. */
    __asm__("" : "+r"(color));
    u32 c = func_001DFE0C(color);
    u32 v = 0xFF00FF00;
    v &= c;
    v |= ((c & 0xFF) << 16) + ((c >> 16) & 0xFF);
    func_001F04BC(ref, v | 0x80000000);
    func_004CBD84(&self->panel->ownCommands, &ref);
    func_004CBD84(&self->panel->commands, &ref);
}
#endif
