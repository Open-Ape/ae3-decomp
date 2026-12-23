#include "common.h"
#include "m2c_ee_packed.h"

/* Compares two quadwords. */
static inline s32 equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: turn the packed mask into a flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Name {
    s128 q[2];
};

/* Layouts and names are inferred from the field accesses. */
struct Switch {
    virtual void set(bool);
    u8 enabled;
};
struct Self {
    u8 pad[0x80], data[0xA8], visible, pad129[0x6B], mark, pad195[11];
    Name name;
    u8 first, pad1C1[0x4F], second, pad211[0x2F], third, pad241[15];
    Switch toggle;
    u8 pad258[0x1F8], marked, pad451[11], target[1];
};

/* True when both halves of the name are zero. */
static inline bool unnamed(Self *self)
{
    bool r = false;
    if (equal(self->name.q[0], 0))
        r = equal(self->name.q[1], 0);
    return r;
}

extern "C" {
void *func_002716BC();
/* matching device: the matched definition returns the address as s32. */
void *func_00271764();
void Octaword_fromText(Name *, const char *);
/* matching device: the matched definition declares the name address as s32. */
void func_00371424(void *, void *, s32);
void func_0037A7D0(const Name &);
void MessagePipe_send(void *, const Name &);
extern Name D_00716D80, D_00716DA0, D_00716DC0, D_00716DE0;
extern char D_00716E00[];

static inline void enable(void *flags, void *name)
{
    /* matching device: set the value argument before the name argument. */
    register s32 on asm("a2") = 1;
    func_00371424(flags, name, on);
}

void func_005C8DA4(Self *self)
{
    Name key, name;
    bool on = !self->toggle.enabled;
    Switch *toggle = &self->toggle;
    toggle->set(on);
    Octaword_fromText(&key, D_00716E00);
    MessagePipe_send(self->target, key);
    if (self->visible) {
        key = D_00716D80;
        func_0037A7D0(key);
    }
    for (s32 i = 0; i < 2; i++)
        key.q[i] = 0;
    if (unnamed(self)) {
        s32 mode = self->first ? 1 : self->third ? 2 : 0;
        switch (mode) {
        case 0:
            name = D_00716DA0;
            func_0037A7D0(name);
            break;
        case 1:
            name = D_00716DC0;
            func_0037A7D0(name);
            break;
        case 2:
            name = D_00716DE0;
            func_0037A7D0(name);
            break;
        }
    } else {
        name = self->name;
        func_0037A7D0(name);
    }
    enable(func_00271764(), self->data);
    if (self->second)
        func_00371424(func_002716BC(), self->data, 1);
    if (self->mark)
        self->marked = 1;
}
}
