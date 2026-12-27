#include "common.h"

typedef struct { s128 a, b; } Name;
typedef struct { const char *key; const char *value; } Entry;

int strcmp(const char *, const char *);
Name Octaword_fromText(const char *);
extern char D_00708110[];

typedef struct {
    u8 pad0[0x10];
    Name name;
} Obj;

/* Reads the name of the motion sequence that begins here. */
void PathSequenceReader_readSequence(Obj *self, Entry *e)
{
    for (; e->key != NULL; e++) {
        if (strcmp(e->key, D_00708110) == 0) {
            Name n = Octaword_fromText(e->value);
            self->name = n;
        }
    }
}
