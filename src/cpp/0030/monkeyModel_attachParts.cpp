#include "common.h"
#include "name_compare.h"

/* The 0x20 stride and both packed tests identify two halves per name. */
struct Name {
    u128 a, b;

    static bool empty(const u128 &a, const u128 &b) {
        return emptyName(a) && emptyName(b);
    }
};

struct Data {
    u8 pad[0x220];
    Name names[8];
};

extern "C" s32 Puppet_attachModel(s32 *, const void *);

/* Puts clothes and other parts on the model of a monkey; one of the parts is only worn by monkeys without a gadget. */
extern "C" void monkeyModel_attachParts(s32 *owner, const Data *data, u8 extra)
{
    const Data *base = data;
    int empty = 0;
    int lowZero = emptyName(base->names[0].a);
    /* matching device: defer the first name address until the low half has been tested. */
    asm("" : "+r"(base) : "r"(lowZero));
    /* matching device: form the first argument pointer in the branch delay slot. */
    register const Name *first asm("a1") = &base->names[0];
    if (lowZero)
        empty = emptyName(data->names[0].b) != 0;
    if (empty & 0xFF)
        goto extraNames;
    Puppet_attachModel(owner, first);
    if (Name::empty(data->names[1].a, data->names[1].b))
        goto extraNames;
    Puppet_attachModel(owner, &data->names[1]);
    if (Name::empty(data->names[2].a, data->names[2].b))
        goto extraNames;
    Puppet_attachModel(owner, &data->names[2]);
    if (Name::empty(data->names[3].a, data->names[3].b))
        goto extraNames;
    Puppet_attachModel(owner, &data->names[3]);
    if (Name::empty(data->names[4].a, data->names[4].b))
        goto extraNames;
    Puppet_attachModel(owner, &data->names[4]);
    if (!Name::empty(data->names[5].a, data->names[5].b))
        Puppet_attachModel(owner, &data->names[5]);

extraNames:
    if (extra && !Name::empty(data->names[7].a, data->names[7].b))
        Puppet_attachModel(owner, &data->names[7]);
    /* matching device: keep the final name address in a1 during the test. */
    register const Name *last asm("a1") = &data->names[6];
    if (!Name::empty(data->names[6].a, data->names[6].b))
        Puppet_attachModel(owner, last);
}
