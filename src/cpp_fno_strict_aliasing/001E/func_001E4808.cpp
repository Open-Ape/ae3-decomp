/* matching device: -fno-strict-aliasing keeps the name copy before the table store. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: compare all four words of the name lane. */
static inline s32 Eq128(s128 a, s128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    /* matching device: pack and reduce the four equality masks. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1"
            : "=r"(r) : "r"(t));
    return r;
}

struct Name_001E4808 {
    s128 a, b;
    Name_001E4808() {}
    Name_001E4808(const Name_001E4808 &other) { __builtin_memcpy(this, &other, sizeof(Name_001E4808)); }
};

extern "C" {
extern Name_001E4808 D_006DB840, D_006DB860;
extern u8 D_006AD5E0[];
s32 func_001EE6E4(const Name_001E4808 &);
void func_004CB1A0(void *);
void func_001EF33C(void *);
}

struct Target_001E4808 {
    u8 pad[0x210];
    Name_001E4808 name;
    ~Target_001E4808() { func_004CB1A0(this); }
};

struct Owner_001E4808 {
    void *table;
    u8 pad[0x14];
    Target_001E4808 *obj;
};

void operator delete(void *) throw();

/* The name and owner layouts follow the two non-deleting destructor entries. */
extern "C" void func_001E4808(Owner_001E4808 *self)
{
    Name_001E4808 name;
    Name_001E4808 key = D_006DB840;
    self->table = D_006AD5E0;
    name.a = name.b = 0;

    /* matching device: keep the target in t4 and release a0 after loading it. */
    register Target_001E4808 *target asm("t4") = self->obj;
    asm("" : "+r"(target) : : "a0");
    s32 same = 0;
    if (Eq128(target->name.a, key.a))
        same = Eq128(target->name.b, key.b) != 0;
    if ((u8)same)
        name = Name_001E4808(D_006DB860);
    func_001EE6E4(name);
    delete self->obj;
    func_001EF33C(self);
    operator delete(self);
}
