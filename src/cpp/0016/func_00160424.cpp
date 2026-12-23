#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Compares four packed words and reduces the masks to one flag. */
static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)mask);
    u128 full = (u128)packed;
    u64 bits = full;
    s32 flag;
    /* matching device: invert the packed mask outside the scheduler's view. */
    __asm__("nor %0,$0,%1" : "=r"(flag) : "r"(bits));
    flag = (u32)flag < 1;
    return flag;
}

/* The two halves of a key occupy consecutive quadwords. */
struct Key {
    u128 a, b;
    Key(const Key &o) { *this = o; }
    int operator==(Key k) const
    {
        s32 low;
        /* matching device: the empty statements use each flag after its test, so the test is not folded into the
           branch or the result. */
        return (low = equal(a, k.a)) != 0 && ({
            u128 half = k.b;
            __asm__("" : "+r"(half) : "r"(low));
            s32 high = equal(b, half);
            s32 same = high != 0;
            __asm__("" : "+r"(same) : "r"(high));
            same;
        });
    }
};

/* matching device: compare with a copy of the temporary key, which keeps both on the stack. */
static inline const Key &same(const Key &k)
{
    return k;
}

struct Item {
    virtual void slot0();
    virtual void slot1();
    virtual void stop();
};
struct Owner {
    u8 pad[0x20];
    u8 part[0xD8];
    void *manager;
};
struct Object {
    u8 pad[8];
    Owner *owner;
    Item *item;
    u8 pad10[0x24];
    bool flags[2];
};

extern "C" {
extern const Key D_006CD760, D_006CD780, D_006CD7A0;
Key Octaword_fromText(const char *);
/* matching device: the definition names its own list and entry types. */
void func_0049CD3C(void *, Item *);
void func_00166330(void *);
}

extern "C" void func_00160424(Object *self, const char *text)
{
    Key key = Octaword_fromText(text);
    if (key == same(Key(D_006CD760)) && self->item) {
        self->item->stop();
        func_0049CD3C(self->owner->manager, self->item);
        self->item = 0;
    } else if (key == same(Key(D_006CD780))) {
        self->flags[0] = false;
    } else if (key == same(Key(D_006CD7A0))) {
        func_00166330(self->owner->part);
        self->flags[1] = false;
    }
}
