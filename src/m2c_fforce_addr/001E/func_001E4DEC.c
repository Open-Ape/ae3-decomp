#include "text_panel.h"

typedef struct { u16 *begin, *end; } Buffer;

extern const char D_006DB8A0[];
u16 *func_001E1FA4(s32, const char *);
void func_004C9B58(LettersList *, u16 **, u16 **);
void func_004C9CB4(CommandList *, TextCommand **, TextCommand **);
void func_004CBD84(CommandList *, TextCommand **);
void *_Znwj(unsigned);
s32 func_001F0430(TextCommand *, s32);
void *memmove(void *, const void *, unsigned);

/* matching device: -fforce-addr keeps each list address ready for the slow path. */
/* Adds a command that shows the collected letters, and empties the buffer. */
void func_001E4DEC(TextPanel *self, Buffer *src)
{
    u16 *copy;
    TextCommand *entry;
    s32 length = src->end - src->begin;
    if (length != 0) {
        s32 i;
        u16 *first, *last;
        copy = func_001E1FA4(length * 2 + 2, D_006DB8A0);
        i = 0;
next:
        if (i < (unsigned)(src->end - src->begin)) goto append;
        LettersList *texts = &self->texts;
        u16 **place = texts->last;
        if (place != texts->limit) {
            if (place)
                *place = copy;
            texts->last = place + 1;
        } else {
            func_004C9B58(texts, place, &copy);
        }
        TextCommand **slot = &entry;
        TextCommand *p = _Znwj(sizeof(TextCommand));
        func_001F0430(p, 1);
        *slot = p;
        CommandList *own = &self->ownCommands;
        TextCommand **tail = own->last;
        if (tail != own->limit) {
            if (tail)
                *tail = p;
            own->last = tail + 1;
        } else {
            func_004C9CB4(own, tail, slot);
        }
        func_004CBD84(&self->commands, slot);
        first = src->begin;
        last = src->end;
        /* The source erases its whole range, leaving a zero-length move. */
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
