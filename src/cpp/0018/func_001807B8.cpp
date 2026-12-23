#include "m2c_ee_packed.h"

/* Layouts inferred from the virtual lookup and the type switch. */
struct Name { s128 lo, hi; };
struct Entry { u32 type; };
struct Object {
    virtual void slot0();
    virtual void slot1();
    virtual Entry *find(s128);
    u8 pad[12];
    s128 name;
};

extern "C" {
extern const s128 D_006CF230, D_006CF240, D_006CF250, D_006CF260;
void func_00112248();
void func_00112258();
void Octaword_fromText(Name *, const char *);
const Name *func_002393A8(Entry *);
const Name *func_002393C0(Entry *);
const Name *func_002393DC(Entry *);
const Name *func_002393F8(Entry *);
const Name *func_00239414(Entry *);
const Name *func_00239430(Entry *);
}

static inline s32 matches(s128 input, s128 pattern)
{
    /* matching device: reuse the pattern register for the packed result. */
    register s128 key asm("t7") = pattern;
    m2c_ee_v2di mask;
    m2c_ee_v2di value = (m2c_ee_v2di)input;
    /* matching device: use the zero register for both byte comparisons. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(key));
    /* matching device: invert the first mask using the same zero register. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    /* matching device: mask the name in place. */
    asm("pand %0,%0,%1" : "+r"(value) : "r"(mask));
    /* matching device: compare in the key register. */
    asm("pceqw %0,%1,%0" : "+r"(key) : "r"(value));
    s32 result;
    /* matching device: reduce the packed word comparisons to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,%0,$0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(key));
    return result;
}

extern "C" s32 func_001807B8(Object *self)
{
    if (!self)
        return 1;
    if (matches(self->name, D_006CF230))
        return 0;
    func_00112248();
    Entry *first = self->find(D_006CF240);
    func_00112258();
    if (first)
        return 0;
    Entry *entry = self->find(D_006CF250);
    if (entry) {
        Name name;
        Octaword_fromText(&name, 0);
        switch (entry->type) {
        case 0: name = *func_002393A8(entry); break;
        case 1: name = *func_002393C0(entry); break;
        case 2: name = *func_002393DC(entry); break;
        case 3: name = *func_002393F8(entry); break;
        case 4: name = *func_00239414(entry); break;
        case 5: name = *func_00239430(entry); break;
        case 6: break;
        }
        return !matches(name.lo, D_006CF260);
    }
    return 1;
}
