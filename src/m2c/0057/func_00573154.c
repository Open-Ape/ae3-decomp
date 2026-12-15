#include "common.h"

typedef struct { s128 a, b; } Name;
typedef struct { const char *key; const char *value; } Entry;

int strcmp(const char *, const char *);
Name func_0035AB88(const char *);
extern char D_00708110[];

typedef struct {
    u8 pad0[0x10];
    Name name;
} Obj;

void func_00573154(Obj *self, Entry *e)
{
    for (; e->key != NULL; e++) {
        if (strcmp(e->key, D_00708110) == 0) {
            Name n = func_0035AB88(e->value);
            self->name = n;
        }
    }
}
