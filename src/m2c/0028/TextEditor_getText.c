#include "name_entry_panel.h"

extern const char D_00691FC0[], D_006EF3A8[]; /* a space and a line break */
int strcmp(const char *, const char *);
char *strcat(char *, const char *);

/* Joins the characters that have been entered into one text, with a line break after the first line. The panel on side
   0 has one line, the other one two. In the Japanese version a line has ten characters. */
#ifdef VERSION_SCPS_15096
/* The entered text in UTF-8 without the spaces at its end, with a line break after the first line; empty if the player
 * cancelled. */
char *TextEditor_getText(Panel *self)
{
    self->joined[0][0] = 0;
    if (self->result) {
        s32 i;
        s32 len = 9;
        if (self->side)
            len = 19;
        for (; len >= 0; --len) {
            if (strcmp(self->text[len], D_00691FC0))
                break;
        }
        ++len;
        for (i = 0; i < len; ++i) {
            if (i == 10)
                strcat(self->joined[0], D_006EF3A8);
            strcat(self->joined[0], self->text[i]);
        }
    }
    return self->joined[0];
}
#else
/* The entered text in UTF-8 without the spaces at its end, with a line break after the first line; empty if the player
 * cancelled. */
char *TextEditor_getText(Panel *self)
{
    self->joined[0][0] = 0;

    if (self->result) {
        s32 n;
        if (self->side)
            goto twice;
        n = self->lineLength;
trim: ;

        s32 len = n - 1;
        if (len >= 0) {
            /* The index is added first, then the place of the text in the panel. */
            char *last = ((Panel *)(8 * len + (u32)self))->text[0];
            do {
                if (strcmp(last, D_00691FC0))
                    break;
                --len;
                last -= 8;
            } while (len >= 0);
        }
        ++len;
        if (len > 0) {
            /* matching device: keep the length live separately from the cursor. */
            s32 total = len;
            asm("" : "+r"(total));
            asm("" : "+r"(self));
            s32 i = 0;
            char *p = self->text[0];
            do {
                if (i == self->lineLength)
                    strcat(self->joined[0], D_006EF3A8);
                strcat(self->joined[0], p);
                ++i;
                p += 8;
            } while (i < total);
        }
        goto done;
twice:
        n = 2 * self->lineLength;
        goto trim;
    }
done: ;
    /* matching device: form the result once from the receiver in s1. */
    register Panel *receiver asm("s1") = self;
    asm("" : "+r"(receiver));
    return receiver->joined[0];
}
#endif
