#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: compare all four words in one EE packed operation. */
static inline s32 equal(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 result;
    /* matching device: reduce the four equality flags to a scalar. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

/* The two halves of a key occupy consecutive quadwords. */
struct Key {
    u128 a, b;
    /* matching device: stop after the first differing quadword. */
    bool operator==(const Key &k) const
    {
        return equal(a, k.a) && equal(b, k.b);
    }
};

struct Entry { u8 pad[0x34]; u8 x, y; };
struct Object {
    u8 pad[0x10];
    Key key;
    u8 pad30[0x318 - 0x30];
    u8 x, y;
    u8 pad31A[10];
    Entry *entry;
};

extern "C" {
extern char D_006CD840[];
Key Octaword_fromText(const char *);
s32 func_00161ED0(Object *);
Entry *func_0016DB9C(const Key &);
}

extern "C" s32 func_00161DD8(Object *self)
{
    Key key = self->key;
    if (self->entry)
        func_00161ED0(self);
    if (!(key == Octaword_fromText(D_006CD840))) {
        Entry *entry = func_0016DB9C(key);
        if (!entry) {
            self->key = Octaword_fromText(D_006CD840);
            return 0x8000;
        }
        self->entry = entry;
        s32 x = entry->x;
        if (x)
            self->x = x;
        s32 y = self->entry->y;
        if (y)
            self->y = y;
    }
    return 0;
}
