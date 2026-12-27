/* The number of characters that have been entered. An empty slot holds a space: the spaces at the end do not count. */
#include "name_entry_panel.h"

extern char D_00691FC0[]; /* a space */
extern s32 strcmp(const char *, const char *);

#ifdef VERSION_SCPS_15096
/* Number of characters that have been entered, without the spaces at the end; 0 if the player cancelled. */
s32 TextEditor_getLength(Panel *self)
{
    s32 i = 0;
    if (self->result) {
        i = 9;
        if (self->side)
            i = 19;
        for (; i >= 0; --i) {
            if (strcmp(self->text[i], D_00691FC0) != 0)
                break;
        }
        ++i;
    }
    return i;
}
#else
/* Number of characters that have been entered, without the spaces at the end; 0 if the player cancelled. */
s32 TextEditor_getLength(Panel *self)
{
    s32 i = 0;
    if (self->result) {
        /* matching device: share the count load in the branch delay slot. */
        register s32 count asm("t7");
        if (self->side)
            goto twice;
        count = self->lineLength;
scan:
        for (i = count - 1; i >= 0; i--) {
            if (strcmp(self->text[i], D_00691FC0) != 0)
                break;
        }
        i++;
        goto done;

twice:
        count = self->lineLength * 2;
        goto scan;
    }
done:
    return i;
}
#endif
