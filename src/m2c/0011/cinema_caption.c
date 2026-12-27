#include "common.h"

typedef struct { u16 start, end; char text[64]; } Entry;
extern char D_006C4078[];
extern int sprintf(char *, const char *, ...);

/* Stores one spoken line of the film: its first frame, its last frame and the text. */
void captionKeeper_setCaption(Entry **owner, int index, Entry *source) {
    int offset = index * sizeof(Entry);
    Entry *dest = (Entry *)(offset + (unsigned)*owner);
    dest->start = source->start;
    dest->end = source->end;
    sprintf(dest->text, D_006C4078, source->text);
}
