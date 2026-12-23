#include "text_panel.h"
#include <string.h>

/* The parts of a document, each with a list of commands. */
typedef struct { TextCommand **begin, **end; } Group;
typedef struct { Group **begin, **end; } Groups;
typedef struct { u8 pad[0x14]; Groups *list; } Resource;

extern char D_006DB828[], D_006DB910[];
void _ZSt20__throw_out_of_rangePKc(const char *);
s32 func_003704E8(s32);
u32 func_001E1FA4(s32, const char *);
void func_001F12B0(const u8 *, s32, u16 *, s32);
void func_004CBD2C(LettersList *, u16 **);
void func_004CBD84(CommandList *, TextCommand **);

/* Takes over the commands of a part of a document and turns its texts into letters of 16 bits. */
void func_001E5A74(TextLabel *self, u32 index)
{
    u16 *buffer;
    /* matching device: keep the byte capacity in s1 during allocation and decoding. */
    register s32 capacity asm("s1");
    /* matching device: save the original index in s2 across both calls. */
    register u32 position asm("s2") = index;
    /* matching device: end the incoming index lifetime before looking up the list. */
    asm("" : "+r"(position));
    index = position;
    Groups *groups = ((Resource *)func_003704E8(self->panel->document))->list;
    if (index >= (u32)(groups->end - groups->begin))
        _ZSt20__throw_out_of_rangePKc(D_006DB828);

    /* matching device: compute the byte offset separately in t6. */
    register u32 offset asm("t6") = index * 4;
    /* matching device: preserve the byte offset until the group load. */
    asm("" : "+r"(offset));
    Group *group = *(Group **)((u8 *)groups->begin + offset);
    TextCommand **first = group->begin;
    /* matching device: use t5 for the cursor at the branch into the loop. */
    register TextCommand **current asm("t5") = first;
    if (first != group->end) {
        TextCommand **it = first;
        /* matching device: keep the saved iterator separate from the first test. */
        asm("" : "+r"(it) : : "memory");
        do {
            TextCommand *item = *current;
            s32 type = item->type;
            /* matching device: keep the lower and upper tests separate for types 2 through 5. */
            if (type != 1) {
                if (type > 0) {
                    if (type < 6)
                        goto append;
                }
            } else {
                s32 size = strlen(item->letters);
                capacity = size * 3;
                /* matching device: finish the capacity calculation before allocation. */
                asm("" : "+r"(capacity));
                buffer = (u16 *)func_001E1FA4(capacity, D_006DB910);
                func_001F12B0((const u8 *)(*it)->letters, size, buffer, capacity);
                func_004CBD2C(&self->panel->texts, &buffer);
            append:
                func_004CBD84(&self->panel->commands, it);
            }
            current = ++it;
        } while (it != group->end);
    }
}
