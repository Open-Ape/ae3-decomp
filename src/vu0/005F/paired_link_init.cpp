/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    u128 lo, hi;
};
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");
struct Link { const char *vt; u8 pad[12]; Entry entry; };
struct Child {
    const char *vt;
    u8 pad[0x2C];
    u128 pos, dir;
    u8 pad50[0x3C];
    Link *link;
    u8 pad90[16];
    Entry entry;
    u128 origin;
};
struct Listener {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    u8 end[0xC];
};
struct Settings { Name keys[6]; u8 rest[0xE20]; };
struct Record { Name key; u128 pos, dir, scale; };
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    u128 pos, dir, scale;
    u8 paused;
    const char *vt2;
    u8 active;
    s32 first, second;
    f32 time;
    bool running;
    void *manager;
    Entry start;
    Child *child;
    Link *link;
    Entry end;
    u8 pad1080[0x20];
    bool enabled;
    f32 timer;
    void *extra;
    s32 fields[9];
    bool done;
    u32 state[2];
    bool visible, playing, finished;
    const char *vt3;
    Self *owner;
    u8 sub[8];
    Vec point;
};
extern "C" {
extern const char D_0071AE70[], D_006B5E20[], D_006B5ED8[], D_006B5E58[], D_0071AE80[],
                  D_006B5E68[], D_006B5EF0[], D_006B5F18[], D_0071AE90[], D_006B5EA0[];
extern void *D_00649D60;
/* matching device: a few matched definitions elsewhere use plainer types for these calls
   (func_0027240C, func_005F8DC8 and func_005F9040 as word functions); the registers are the same. */
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
/* matching device: the 32-byte name is a value in the matched definition; it is passed here by
   reference to a copy the caller makes, which is the same call. */
void func_00379B9C(Entry *, const Name &, s32);
void func_00378AEC(void *, Self *);
void func_0035AB88(Name *, const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
void func_0020B498(Child *, const Name &);
void func_0020B8F0(Child *);
void func_0037D5C0(void *);
void func_00381CCC(void *, Self *);
Record *func_0027240C(void *, const Name *);
void func_005F7DB8(Settings *);
bool func_005F9040(Self *);
void func_005F8DC8(Self *);
}

static inline int Equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 bits = packed;
    u64 inverted = ~bits;
    int result;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

static inline bool Blank(const Self *self, int i)
{
    return Equal(self->settings.keys[i].lo, 0) && Equal(self->settings.keys[i].hi, 0);
}

static inline bool Present(const Self *self, int i)
{
    bool same = Blank(self, i);
    return !same;
}

/* The same test with the first half already loaded. */
static inline bool BlankFrom(u128 lo, const Self *self)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(lo, 0));
    int inverted;
    /* matching device: the opaque complement and the pinned flag, kept alive on the taken path,
       hold the reduction and its branch apart. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(packed));
    register int first asm("$14") = (u32)inverted < 1;
    bool same = false;
    if (first) {
        asm("" : : "r"(first));
        same = Equal(self->settings.keys[5].hi, 0);
    }
    return same;
}

extern "C" void func_005F7808(Self *self, const Settings *settings)
{
    /* matching device: an unused quadword at the bottom of the frame. */
    u128 spare[1];
    Name name;
    Entry result;
    Name key;
    func_0020AE70(self, D_0071AE70, 0x1100, &settings->keys[1], 5);
    self->vt = D_006B5E20;
    self->settings = *settings;
    self->paused = false;
    self->vt2 = D_006B5ED8;
    self->active = false;
    self->second = 9;
    self->first = 9;
    f32 zero = 0.0f;
    self->time = zero;
    self->running = false;
    func_00379864(&self->start);
    func_00379864(&self->end);
    func_0037A6DC(&self->timer, zero);
    self->extra = 0;
    self->fields[0] = 0;
    self->fields[1] = 0;
    self->fields[2] = 0;
    self->fields[3] = 0;
    self->fields[4] = 0;
    self->fields[5] = 0;
    self->fields[6] = 0;
    self->fields[7] = 0;
    self->fields[8] = 0;
    self->done = false;
    func_0037D5C0(self->state);
    self->visible = true;
    self->finished = self->playing = false;
    self->vt3 = D_006B5E58;
    self->owner = self;
    func_00381CCC(self->sub, self);
    self->point = basis;
    const Name *key3 = &self->settings.keys[3];
    u128 scale;
    if (Present(self, 3)) {
        Record *r = func_0027240C(D_00649D60, key3);
        u128 pos = r->pos, dir = r->dir;
        self->pos = pos;
        self->dir = dir;
        scale = r->scale;
    } else {
        /* The original reads the direction before it is set when key 3 is blank. */
        /* matching device: skipping the declaration keeps it live from the function entry, so it
           takes a saved register. */
        goto fill;
        u128 unset;
    fill:
        self->dir = unset;
        self->pos = (u128)basis;
        scale = (u128)basis;
    }
    self->scale = scale;
    func_005F7DB8(&self->settings);
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    Listener *listener = (Listener *)::operator new(sizeof(Listener));
    func_0035AB88(&name, D_0071AE80);
    func_00378100(listener, name);
    listener->vt = D_006B5E68;
    listener->timer = 0;
    func_00378820(self->manager, listener);
    name = self->settings.keys[4];
    func_00379B9C(&result, name, 1);
    u128 lo = self->settings.keys[5].lo;
    /* matching device: cleared through a pointer so both stores follow the key load. */
    u128 *cleared = &name.lo;
    cleared[0] = 0;
    cleared[1] = 0;
    self->start = result;
    if (BlankFrom(lo, self)) {
        self->end.pos = self->pos;
    } else {
        key = self->settings.keys[5];
        func_00379B9C(&result, key, 1);
        self->end = result;
    }
    Child *child = (Child *)::operator new(sizeof(Child));
    key = self->settings.keys[1];
    func_0020B498(child, key);
    child->vt = D_006B5EF0;
    func_00379864(&child->entry);
    self->child = child;
    child->pos = self->start.pos;
    child->dir = self->end.pos;
    child->origin = self->pos;
    func_0020B8F0(child);
    Link *link = (Link *)::operator new(sizeof(Link));
    link->vt = D_006B5F18;
    func_00379864(&link->entry);
    self->link = link;
    link->entry = self->end;
    func_00379864(&result);
    self->link->entry = result;
    self->child->link = self->link;
    self->enabled = func_005F9040(self);
    void *extra = ::operator new(4);
    func_00378AEC(extra, self);
    self->extra = extra;
    if (self->enabled) {
        func_005F8DC8(self);
        Listener *second = (Listener *)::operator new(sizeof(Listener));
        func_0035AB88(&key, D_0071AE90);
        func_00378100(second, key);
        second->vt = D_006B5EA0;
        second->timer = 0;
        func_00378820(self->extra, second);
    }
}
