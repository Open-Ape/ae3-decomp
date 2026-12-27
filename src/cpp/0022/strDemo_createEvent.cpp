/* Register a debug name for the key, then build the matching key object (two kinds). */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    u128 a;
    u128 b;
};

struct StrDemoEvent {
    virtual void v0();
    v4si pad;
    Name name;
    s32 n;
    StrDemoEvent(const Name &k) : name(k), n(0) {}
};

struct StrDemoPlaceholder {
    virtual void v0();
    Name name;
    s32 n;
    StrDemoPlaceholder(const Name &k) : name(k), n(0) {}
};

extern "C" {
void *strDemo_getSeenKey(Name *out, const Name *k);
void *getGameValues(void);
void Variables_setNumber(void *, void *, s32);
u8 strDemo_exists(const Name *k);
void *strDemo_createEvent(const Name *k);
}

void *strDemo_createEvent(const Name *k)
{
    Name label;
    strDemo_getSeenKey(&label, k);
    void *owner = getGameValues();
    /* matching device: preserve argument preparation order. */
    void *table = owner;
    register Name *key asm("a1") = &label;
    __asm__("" : "+r"(key));
    Variables_setNumber(table, key, 1);
    if (strDemo_exists(k)) {
        return new StrDemoEvent(*k);
    }
    return new StrDemoPlaceholder(*k);
}
