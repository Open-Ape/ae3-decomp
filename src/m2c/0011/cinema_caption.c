#include "common.h"

typedef struct { u16 start, end; char text[64]; } Entry;
extern char D_006C4078[];
extern int func_0042BE90(char *, const char *, ...);

void func_00116524(Entry **owner, int index, Entry *source) {
    int offset = index * sizeof(Entry);
    Entry *dest = (Entry *)(offset + (unsigned)*owner);
    dest->start = source->start;
    dest->end = source->end;
    func_0042BE90(dest->text, D_006C4078, source->text);
}
