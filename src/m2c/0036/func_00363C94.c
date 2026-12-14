#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 sprintf(char *, const char *, ...);

extern char D_00714580[];

typedef struct {
    Name name;
    s32 id;
    char text[1];
} Label;

void func_00363C94(Label *self, Name *name, s32 id)
{
    Name copy = *name;
    self->id = id;
    self->name = copy;
    sprintf(self->text, D_00714580, (char *)&self->name);
}
