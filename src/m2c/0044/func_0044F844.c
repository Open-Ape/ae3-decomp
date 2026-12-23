#include "common.h"

/* The lookup returns an object with a method at vtable offset 0x3C. */
typedef struct Entry Entry;
struct Entry { s32 (**vt)(Entry *, s32); };
typedef struct { u8 pad[16]; u8 key[36]; s32 index; } Object;
Entry *entities_find_0020B130(const void *);
extern const char D_006BA018[], D_006BA260[], D_006BA288[];
char *strcpy(char *, const char *);
int sprintf(char *, const char *, ...);

char *func_0044F844(Object *p, char *dst)
{
    /* matching device: retain the owner before taking its key address. */
    __asm__("" : "+r"(p));
    const void *key = p->key;
    strcpy(dst, D_006BA018);
    if (entities_find_0020B130(key)) {
        Entry *e = entities_find_0020B130(key);
        s32 value = e->vt[15](e, p->index);
        if (!value) {
            sprintf(dst, D_006BA260, p->index);
        } else {
            sprintf(dst, D_006BA288, value);
        }
    }
    return dst;
}
