#include "text_letter.h"

/* matching device: use the VU0 constant vector as the initial value. */
register TextVector origin asm("vf0");

void func_004630C8(void *, TextVector *, TextVector *);

/* Sets one of the moves of the letter. */
void func_001E3518(TextLetter *self, u32 index, TextVector value)
{
    for (;;) {
        void *moves = &self->moves;
        TextVector *end = self->moves.last;
        TextVector *begin = self->moves.first;
        if (index < (u32)(end - begin)) {
            /* matching device: keep the base separate from the scaled index. */
            asm("" : "+r"(begin));
            *(TextVector *)((u8 *)begin + (index << 4)) = value;
            return;
        }

        TextVector initial;
        /* matching device: store the default element in the capacity test slot. */
        asm("sqc2 %1,%0" : "=m"(initial) : "j"(origin));
        if (end != self->moves.limit) {
            if (end)
                *end = origin;
            self->moves.last = end + 1;
        } else {
            func_004630C8(moves, end, &initial);
        }
    }
}
