#include "common.h"

struct Name { u128 a, b; };

struct Actor_0045167C {
    u8 pad0[0xE0];
    void *table;
};

struct Obj_0045167C {
    u8 pad0[0x10];
    Name name;
    u8 pad30[4];
    s32 id;
    char buf[0x40];
};

extern "C" {
extern char D_006BA018[];
extern char D_006BA388[];
s32 func_00450C48(Obj_0045167C *);
Actor_0045167C *entities_find_0020B130(Name *);
s32 func_0010F818(void *, s32);
char *func_0010F834(void *, s32);
char *strcpy(char *, const char *);
}

extern "C" char *func_0045167C(Obj_0045167C *self)
{
    if (func_00450C48(self) == 0) {
        return D_006BA018;
    }
    void *table = entities_find_0020B130(&self->name)->table;
    if (func_0010F818(table, self->id) != -1) {
        strcpy(self->buf, func_0010F834(table, self->id));
    } else {
        strcpy(self->buf, D_006BA388);
    }
    return self->buf;
}
