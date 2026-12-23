#include "common.h"

typedef int Words __attribute__((mode(V4SI)));
typedef short Halves __attribute__((mode(V8HI)));

/* Zero when the two quadwords are equal. */
static inline s64 Difference(s128 a, s128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 mask = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)eq);
    return ~(s64)mask;
}

static inline s32 Equal(s128 a, s128 b)
{
    s64 difference = Difference(a, b);
    s32 flag;
    /* matching device: keep the flag as a separate register value. */
    asm("sltiu %0,%1,1" : "=r"(flag) : "r"(difference));
    return flag;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &other) const { return Equal(lo, other.lo) && Equal(hi, other.hi); }
    /* The same comparison for the first name of a chain. */
    bool isFirst(const Name &other) const
    {
        s64 difference = Difference(lo, other.lo);
        s32 flag;
        s32 result;
        /* matching device: name the result as a second output so that clearing it stays after the flag. */
        asm("sltiu %0,%2,1" : "=r"(flag), "=r"(result) : "r"(difference));
        result = false;
        if (flag)
            result = Equal(hi, other.hi) != 0;
        return (u8)result;
    }
};

struct Option { const char *name, *value; };

/* The settings block is shared until the first option changes it. Offsets inferred from the stores below. */
struct Settings {
    u8 pad[0x20];
    Name ambush;
    u8 pad40[0xC0];
    Name reaction;
    u8 pad120[0xBC];
    f32 enterStride;
    u8 pad1E0[4];
    f32 jumpStride;
    u8 pad1E8[0x48];
    f32 walkVelocity;
    u8 pad234[0x2C];
};

struct Target { u8 pad[0x20]; s128 position; };

struct Actor {
    u8 pad[0xA0];
    Name model;
    u8 padC0[0x10];
    u8 core[0x10];
    Settings *settings;
    u8 padE4[0x2C];
    s32 *path;
    s32 pathLength;
    u8 pad118[8];
    s128 target;
    u8 pad130[0x28];
    f32 fitHeight;
    u8 pad15C[0x44];
    Name leader, root, monkey;
    u8 pad200[0x20];
    s32 hasRoot;
    u8 pad224[0x77C];
    bool ownsSettings, hasPath;
};

extern "C" {
/* matching device: the names are not const, so each copy stores after both of its loads. */
extern Name D_006CF760, D_006CF780, D_006CF7A0, D_006CF7C0, D_006CF7E0, D_006CF800, D_006CF850;
extern Name D_006CF870, D_006CF890, D_006CF8B0, D_006CF8D0, D_006CF8F0, D_006CF910;
extern const char *D_006A6644;
extern void *D_00649D60;
Name Octaword_fromText(const char *);
void func_0017948C(void *, const char *);
void func_001794BC(void *, const char *);
s32 *func_0018B020(const char *, s32 *);
Target *func_0027240C(void *, const Name &);
f32 atoff(const char *);
void *_Znwj(u32);
void func_004B4E9C(void *);
void *memcpy(void *, const void *, u32);
}

struct Configurator {
    void *vtable;
    Actor *actor;
    Settings *settings()
    {
        if (!actor->ownsSettings) {
            Settings *copy = (Settings *)_Znwj(sizeof(Settings));
            func_004B4E9C(copy);
            memcpy(copy, actor->settings, sizeof(Settings));
            Actor *owner = actor;
            owner->settings = copy;
            owner->ownsSettings = true;
        }
        return actor->settings;
    }
};

extern "C" void func_004B132C(Configurator *self, s32 count, const Option *option)
{
    Name key = Octaword_fromText(option->name);
    /* The option count only drives an empty loop. */
    for (s32 i = 0; i < count; ++i) {}
    if (key.isFirst(Name(D_006CF760))) {
        func_0017948C(self->actor->core, option->value);
        return;
    }
    if (key == Name(D_006CF780)) {
        func_001794BC(self->actor->core, option->value);
        return;
    }
    if (key == Name(D_006CF7A0)) {
        self->settings()->walkVelocity = atoff(option->value);
        return;
    }
    if (key == Name(D_006CF7C0)) {
        self->settings()->jumpStride = atoff(option->value);
        return;
    }
    if (key == Name(D_006CF7E0)) {
        self->settings()->enterStride = atoff(option->value);
        return;
    }
    if (key == Name(D_006CF800)) {
        Settings *settings = self->settings();
        settings->ambush = Octaword_fromText(option->value);
        settings->reaction = Octaword_fromText(D_006A6644);
        return;
    }
    if (key == Name(D_006CF850)) {
        Target *target = func_0027240C(D_00649D60, Octaword_fromText(option->value));
        self->actor->target = target->position;
        return;
    }
    if (key == Name(D_006CF870)) {
        Actor *actor = self->actor;
        if (!actor->hasPath) {
            actor->path = func_0018B020(option->value, &actor->pathLength);
            self->actor->hasPath = true;
        }
        return;
    }
    if (key == Name(D_006CF890)) {
        self->actor->fitHeight = atoff(option->value);
        return;
    }
    if (key == Name(D_006CF8B0)) {
        self->actor->monkey = Octaword_fromText(option->value);
        return;
    }
    if (key == Name(D_006CF8D0)) {
        self->actor->root = Octaword_fromText(option->value);
        self->actor->hasRoot = 1;
        return;
    }
    if (key == Name(D_006CF8F0)) {
        self->actor->leader = Octaword_fromText(option->value);
        return;
    }
    if (key == Name(D_006CF910)) {
        self->actor->model = Octaword_fromText(option->value);
    }
}
