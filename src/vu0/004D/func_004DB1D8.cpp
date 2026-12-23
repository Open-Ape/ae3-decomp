#include "m2c_ee_packed.h"

/* matching device: test the packed comparison in the low 64 bits. */
static inline s32 equalZero(s128 v)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

/* matching device: -mvu0-use-vf1-vf31 enables vf0 for the child transform and its initial offset. */
typedef float Vec __attribute__((vector_size(16)));
register Vec basis asm("vf0");

/* Inferred from the name lookups and the two linked transforms. */
struct Name {
    s128 lo, hi;
    bool empty() const { return equalZero(lo) && equalZero(hi); }
};
struct Settings {
    Name group, names[3];
    f32 x, y;
    u8 flags[2];
};
struct Pose {
    s128 pos;
    struct Tail { s128 data[6]; } rest;
};
struct Link { const char *vt; Pose pose; };
struct Child {
    const char *vt;
    u8 pad[0x2C];
    s128 pos;
    Vec dir;
    u8 pad50[0x3C];
    Link *link;
    u8 pad90[0x10];
    Pose pose;
    Vec origin;
};
struct Self {
    s32 index, ids[16], count;
    u8 valid;
    Child *child;
    Link *link;
    u8 pad54[0xC];
    Settings settings;

    s32 hasName() const { return !empty(); }
    bool empty() const { return equalZero(settings.names[0].lo) && equalZero(settings.names[0].hi); }
};
struct Resource {
    virtual void slot0();
    virtual void release();
};
struct String { char *text; } __attribute__((aligned(16)));
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Work {
    Name key;
    char buffer[64];
    Name value, name;
    String label;
    Alloc alloc;
    String number;
    Pose pose;
};
extern "C" {
extern const char D_006DFE68[], D_006DFE70[], D_006DFE78[], D_006ADC90[], D_006ADCB8[];
extern s32 D_006ADBF8;
void func_0037C27C(const Name &);
int sprintf(char *, const char *, ...);
u32 strlen(const char *);
void func_0037BDC8(Name *, const char *, const char *);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(Resource **, s32);
void func_00627128(String *, const char *, const Alloc *);
String *func_0020A3EC(String *, s32);
String *func_00627550(String *, const String *);
void func_006271F8(String *);
const char *func_00627C48(String *);
void Octaword_fromText(Name *, const char *);
void func_0020B498(Child *, const Name &);
void func_00379864(Pose *);
void func_0020B8F0(Child *);
void func_0020BD78(Name *, s32, f32);

void func_004DB1D8(Self *self, const Settings *settings)
{
    Work w;
    self->count = 0;
    self->valid = 1;
    self->index = 0;
    self->settings = *settings;
    for (u32 i = 0; i < 16; ++i)
        self->ids[i] = -1;

    w.key = self->settings.group;
    func_0037C27C(w.key);
    for (s32 i = 0; i < 16; ++i) {
        w.key.hi = w.key.lo = 0;
        sprintf(w.buffer, D_006DFE68, i + 1);
        func_0037BDC8(&w.value, w.buffer, D_006DFE70);
        if (strlen((const char *)&w.value)) {
            w.key.lo = w.value.lo;
            w.key.hi = w.value.hi;
        } else {
            if (i == 0)
                w.name = self->settings.names[0];
            else if (i == 1)
                w.name = self->settings.names[1];
            else if (i == 2)
                w.name = self->settings.names[2];
            else
                w.name.hi = w.name.lo = 0;
            w.key.lo = w.name.lo;
            w.key.hi = w.name.hi;
        }
        if (w.key.empty())
            break;
        self->ids[i] = func_0025F14C(func_0025F0CC(), &w.key);
        if (self->ids[i] == -1) {
            self->valid = 0;
            return;
        }
        Resource **handle = (Resource **)::operator new(sizeof(Resource *));
        func_0025F5DC(handle, self->ids[i]);
        if (handle) {
            if (*handle)
                (*handle)->release();
            ::operator delete(handle);
        }
    }

    func_00627128(&w.label, D_006DFE78, &w.alloc);
    func_0020A3EC(&w.number, D_006ADBF8++);
    func_00627550(&w.label, &w.number);
    func_006271F8(&w.number);
    Octaword_fromText(&w.name, func_00627C48(&w.label));
    func_006271F8(&w.label);

    Child *child = (Child *)::operator new(sizeof(Child));
    w.value.lo = w.name.lo;
    w.value.hi = w.name.hi;
    func_0020B498(child, w.value);
    child->vt = D_006ADC90;
    func_00379864(&child->pose);
    self->child = child;
    child->pos = (s128)basis;
    /* matching device: pack the offset from four float bit patterns. */
    Vec offset = (Vec)m2c_ee_vec4_bits(100.0f, 0.0f, 0.0f, 1.0f);
    child->origin = child->dir = __builtin_mips5900_vadd(15, basis, offset, basis);
    func_0020B8F0(child);

    Link *link = (Link *)::operator new(sizeof(Link));
    link->vt = D_006ADCB8;
    func_00379864(&link->pose);
    self->link = link;
    func_00379864(&w.pose);
    w.pose.pos = (s128)basis;
    Link *target = self->link;
    target->pose.pos = w.pose.pos;
    self->child->link = target;

    target->pose.rest = w.pose.rest;
    if (self->hasName())
        func_0020BD78(&w.name, 0, settings->y);
}
}
