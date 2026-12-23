#include "m2c_ee_packed.h"
#include "quadword_pair.h"

struct CursorPoint;

struct CursorLane {
    CursorPoint *p;
    s32 i;
    CursorLane(CursorPoint *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct CursorPoint {
    u128 q;
    CursorLane operator[](s32 i) { return CursorLane(this, i); }
};

inline CursorLane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Inferred from the allocations, initialization stores and group calls. */
struct Group {
    void *layout;
    void *data, *slots;
    s32 field0C, field10, field14, field18;
    Group()
    {
        layout = 0;
        slots = 0;
        data = 0;
        field0C = 0;
        field10 = 0;
        field14 = 0;
    }
};
struct Cursor { u8 data[0x60]; };
struct GroupLoader {};

extern "C" {
extern GroupLoader *D_006A3320;
s32 func_0038FCC4(void *, const char *, const char *, const char *);
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038EBB8(Group *, f32, f32);
s32 func_0038E4BC(Group *, const char *);
void func_0038C16C(Cursor *);
#ifdef VERSION_SCPS_15096
void func_0038C1A0(Cursor *, s32);
#else
void func_0038C1A0(Cursor *, s32, const char *, const char *);
#endif
void func_0038C444(Cursor *, s32);
u128 func_0038EE1C(Group *, s32, s32);
void func_0038C44C(Cursor *, f32, f32, f32);
}

static inline GroupLoader *reader()
{
    if (!D_006A3320)
        D_006A3320 = new GroupLoader;
    return D_006A3320;
}

/* Names and selection state inferred from the name copies and the two cursor destinations. */
struct Name { u128 a, b; };
struct Selection {
    Name name, key;
    s32 id;
    bool first;
    Group *group;
    Cursor *cursor;
    Group *extra;
    s32 handle;
    s32 keys[2];
    s32 index, field64;
    bool active, locked, canCancel;
    s32 counter, result;
    Name open, change, confirm, cancel;
};

struct Display { u8 data[0x1000]; };

extern "C" {
/* matching device: weak binding keeps the display reload in a branch-likely delay slot. */
extern Display *D_006A5B08 __attribute__((weak));
extern QuadwordPair D_006F62D0;
extern const char D_006F62F0[], D_006F6308[], D_006F6320[], D_006F6330[];
extern const char D_006F6350[], D_006F6358[], D_006F6368[], D_006F6378[], D_006F6380[], D_006F6388[];
void Octaword_fromText(Name *, const char *);
void func_0038F10C(Group *, f32);
void func_0038ADB4(Display *);
s32 func_0038AE10(Display *, s32, s32);
void func_0038B164(Display *, s32, f32);
void func_0038B1A0(Display *, s32, f32, f32, f32, f32);
void func_0038B5C0(Display *, s32, const char *, const char *, QuadwordPair);
s32 func_00362178(const Name &);
}

static inline s32 zeroHalf(s128 value)
{
    s128 mask = m2c_ee_pceqw(value, 0);
    u64 packed = m2c_ee_ppach(0, mask);
    s32 result;
    /* matching device: reduce the packed equality mask to a word-sized flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~packed));
    return result;
}

static inline bool empty(const Name &name)
{
    return zeroHalf(name.a) && zeroHalf(name.b);
}

/* matching device: invert the short-circuit result before branching. */
static inline bool hasName(const Name &name)
{
    return !empty(name);
}

static inline void setupGroup(Group *&slot, const char *name)
{
    slot = new Group;
    Group *group = slot;
    func_0038D2DC(group, func_0038FCC4(reader(), name, D_006F6350, D_006F6358));
    func_0038D610(group, 1);
    func_0038DA5C(slot, 12);
}

extern "C" void func_0053CA28(Selection *self, const char *name, const char *key, s32 id, bool first, u8 extra)
{
    Octaword_fromText(&self->name, name);
    Octaword_fromText(&self->key, key);
    self->id = id;
    self->first = first;
    self->extra = 0;
    self->canCancel = true;
    self->counter = 0;
    Octaword_fromText(&self->open, D_006F62F0);
    Octaword_fromText(&self->change, D_006F6308);
    Octaword_fromText(&self->confirm, D_006F6320);
    Octaword_fromText(&self->cancel, D_006F6330);

    setupGroup(self->group, D_006F6368);
    func_0038EBB8(self->group, 0, 0);
    self->keys[0] = func_0038E4BC(self->group, D_006F6378);
    self->keys[1] = func_0038E4BC(self->group, D_006F6380);
    Cursor *cursor = new Cursor;
    func_0038C16C(cursor);
    self->cursor = cursor;
#ifdef VERSION_SCPS_15096
    func_0038C1A0(cursor, 1);
#else
    func_0038C1A0(cursor, 1, D_006F6350, D_006F6358);
#endif

    if (extra) {
        setupGroup(self->extra, D_006F6388);
        func_0038F10C(self->extra, 0);
    }
    self->field64 = 0;
    self->index = first ? 0 : 1;
    if (!D_006A5B08) {
        Display *display = new Display;
        func_0038ADB4(display);
        D_006A5B08 = display;
    }
    Display *panel = D_006A5B08;
    self->handle = func_0038AE10(panel, id, 6);
    func_0038B164(panel, self->handle, 0);
    func_0038B1A0(panel, self->handle, 0.06f, 0.68f, 0.94f, 0.96f);
    if (hasName(self->name)) {
        QuadwordPair desc;
        desc = D_006F62D0;
        func_0038B5C0(panel, self->handle, (const char *)&self->name, (const char *)&self->key, desc);
    }

    func_0038C444(self->cursor, 1);
    CursorPoint base;
    CursorPoint &p = base;
    p.q = func_0038EE1C(self->group, self->keys[self->index], 0);
    func_0038C44C(self->cursor, p[0] + 0.05f, p[1] + 0.02f, 1.0f);
    func_00362178(self->open);
    self->active = true;
    self->locked = false;
    self->result = 0;
}
