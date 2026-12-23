#include "common.h"
#include "m2c_ee_packed.h"

static inline s32 equal(s128 a, s128 b)
{
    s128 q = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 n = ~(u64)q;
    s32 r;
    /* matching device: keeps the all-ones test as a value instead of folding it into the branch. */
    asm("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

struct Name {
    s128 lo, hi;
    Name() { hi = 0; lo = 0; }
};
static inline bool operator==(const Name &a, const Name &b) { return equal(a.lo, b.lo) && equal(a.hi, b.hi); }
struct Entry {
    Name name;
    u8 data[0x40];
};
extern "C" void func_005D9B64(void *);
struct Registry;
struct RegistryTable { void *pad[2]; void *(*find)(Registry *, s128); };
struct Registry { RegistryTable *vt; };
struct Self { u8 pad[0x5C]; s32 entries[3]; };
extern "C" {
extern Name D_00718360, D_00718380, D_007183A0;
extern s128 D_00718340;
extern const char D_007183C0[], D_007183D0[];
void func_0037C384(Self *);
s32 sprintf(char *, const char *, ...);
Name func_0037BF20(const char *, const Name &);
Registry *func_0037D348();
void func_0037CB20(void *, const Name &, void *);
void func_005DA760(void *, Entry **);

void func_005DA5B0(Self *self)
{
    func_0037C384(self);
    for (s32 i = 0; i < 32; i++) {
        char text[0x40];
        sprintf(text, D_007183C0, i);
        Name name = func_0037BF20(text, Name(D_00718360));
        if (!(name == Name(D_00718380))) {
            Entry *entry = (Entry *)::operator new(sizeof(Entry));
            func_005D9B64(entry->data);
            entry->name = Name();
            Entry *item = entry;
            entry->name = name;
            char key[0x40];
            sprintf(key, D_007183D0, i);
            const Name &value = func_0037BF20(key, Name(D_007183A0));
            Registry *registry = func_0037D348();
            func_0037CB20(registry->vt->find(registry, D_00718340), value, item->data);
            func_005DA760(self->entries, &item);
        }
    }
}
}
