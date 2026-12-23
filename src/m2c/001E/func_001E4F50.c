#include "text_panel.h"

typedef struct { u16 *begin, *end; } Buffer;

extern const char D_006DB8B0[];
u32 func_001E1FA4(s32, const char *);
void func_004CBD2C(LettersList *, u16 **);
void func_004CBD84(CommandList *, TextCommand **);
void *_Znwj(unsigned);
s32 func_001F0430(TextCommand *, s32);
void *memmove(void *, const void *, unsigned);

/* Adds a command that shows the collected letters as a reading, and empties the buffer. */
void func_001E4F50(TextPanel *self, Buffer *src)
{
    u16 *copy;
    TextCommand *entry;
    s32 length = src->end - src->begin;
    if (length != 0) {
        s32 i;
        u16 *first, *last;
        copy = (u16 *)func_001E1FA4(length * 2 + 2, D_006DB8B0);
        i = 0;
next:
        if (i < (unsigned)(src->end - src->begin)) goto append;
        func_004CBD2C(&self->readings, &copy);
        TextCommand **slot = &entry;
        TextCommand *p = _Znwj(sizeof(TextCommand));
        func_001F0430(p, 9);
        *slot = p;
        func_004CBD84(&self->ownCommands, slot);
        func_004CBD84(&self->commands, slot);
        first = src->begin;
        last = src->end;
        memmove(first, last, 0);
        s32 len = last - first;
        src->end -= len;
        return;
append:
        {
            /* matching device: apply the byte offset after loading the buffer base. */
            u32 off = i * 2;
            copy[i] = *(u16 *)((u8 *)src->begin + off);
        }
        ++i;
        goto next;
    }
}
