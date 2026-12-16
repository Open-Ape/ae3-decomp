/* Register a debug name for the key, then build the matching key object (two kinds). */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    u128 a;
    u128 b;
};

struct C_006AE638 {
    virtual void v0();
    v4si pad;
    Name name;
    s32 n;
    C_006AE638(const Name &k) : name(k), n(0) {}
};

struct C_006AE650 {
    virtual void v0();
    Name name;
    s32 n;
    C_006AE650(const Name &k) : name(k), n(0) {}
};

extern "C" {
void *func_0022C92C(Name *out, const Name *k);
void *func_002716BC(void);
void func_00371424(void *, void *, s32);
u8 func_0022CA8C(const Name *k);
void *func_0022D188(const Name *k);
}

void *func_0022D188(const Name *k)
{
    Name label;
    func_0022C92C(&label, k);
    void *owner = func_002716BC();
    /* matching device: preserve argument preparation order. */
    void *table = owner;
    register Name *key asm("a1") = &label;
    __asm__("" : "+r"(key));
    func_00371424(table, key, 1);
    if (func_0022CA8C(k)) {
        return new C_006AE638(*k);
    }
    return new C_006AE650(*k);
}
