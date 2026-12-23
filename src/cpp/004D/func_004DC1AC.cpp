#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: test the packed comparison in the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

struct Name { s128 lo, hi; };

/* The unset name is zero in both halves. */
struct NoName : Name { NoName() { lo = 0; hi = 0; } };

/* matching device: "same" is an extra input of the low test, so its clear stays in the delay slot;
   the final inversion is kept as its own instruction. */
inline s32 operator!=(const Name &a, const Name &b)
{
    s128 eq = m2c_ee_pceqw(a.lo, b.lo);
    s128 packed;
    s32 same;
    asm("ppach %0,$0,%2" : "=r"(packed), "=r"(same) : "r"(eq));
    u64 inv = ~(u64)packed;
    s32 low;
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(inv), "r"(same));
    same = 0;
    if (low)
        same = equalHalf(a.hi, b.hi) != 0;
    s32 differs;
    asm("xori %0,%1,1" : "=r"(differs) : "r"(same));
    return differs;
}
extern "C" void Octaword_fromText(Name *, const char *) throw();
extern "C" void func_0037BDC8(Name *, const char *, const char *) throw();

/* The string representation and the allocator temporaries follow the release calls. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap; s32 ref; };
struct String;
struct Settings {
    Name group, names[3];
    f32 x, y;
    bool flags[2];
    Settings();
};
struct Target {
    virtual void slot0();
    virtual void slot4();
    virtual void set(s32, s32);
};
struct Finder {
    virtual void slot0();
    virtual void slot4();
    virtual Target *find(s128);
};

extern "C" {
void func_00627128(String *, const char *, const Alloc *) throw();
void func_00626D48(Rep *, Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
extern char D_0072BFB4;
extern const char D_006DFE70[], D_006DFF00[], D_006DFF10[8], D_006DFF18[], D_006DFF20[], D_006DFF30[8], D_006DFF40[];
extern s128 D_006DFE20, D_006DFEF0;
extern void *D_006A3318, *D_006A331C;
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
void func_0020AE18(s32 *, s32, s32, s32, s32, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
Finder *getPlayer();
Finder *func_0037D348();
void MessagePipe_send(void *, const Name *);
s32 func_00207F84();
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void func_002C32F8(s32);
void func_0026CC74(s32);
void func_00202DE8(f32, f32);
void func_003664E8();
void func_00365DEC(const Name *);
void func_00365E84(const Name *);
void *func_001E11E8(const char *);
void *func_003704E8(void *);
void func_001E0D74(void *, const char *, ...);
void func_004DAE44(Settings *) throw();
void func_004DB1D8(void *, const Settings *);
void func_00207924(s32);
}
inline Settings::Settings() { func_004DAE44(this); }

struct String {
    char *p;
    template <u32 N> String(const char (&s)[N], const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48(rep(), &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Rep *rep() const { return (Rep *)p - 1; }
    const char *c_str() const
    {
        const char &zero = D_0072BFB4;
        p[rep()->len] = zero;
        return p;
    }
} __attribute__((aligned(16)));
String operator+(const String &, const String &) throw() __asm__("func_0049BF08");
String toString(s32) throw() __asm__("func_0020A3EC");

/* Partial layout: the title name, the direct name and the three listed names feed the settings. */
struct Self {
    u8 pad0[4];
    u8 started;
    u8 pad5[0xB];
    Name group;
    u8 pad30[0x20];
    Name direct;
    u8 pad70[0x20];
    Name names[3];
    u8 padF0[0x210];
    f32 y, x;
    u8 pad308[0x28];
    u8 slow;
    u8 pad331[0xF];
    u8 player[1];
};

extern "C" void func_004DC1AC(Self *self)
{
    s32 first, second;

    self->started = 1;
    func_0020AD90(&first, 7, 0, 0, 0);
    entities_killKinds(first);
    func_0020AE18(&second, 1, 2, 5, 6, 8, 0, 0, 0);
    entities_setRunningKinds(second);
    getPlayer()->find(D_006DFE20)->set(1, 0);
    {
        Target *pipe = func_0037D348()->find(D_006DFEF0);
        Name event;
        Octaword_fromText(&event, D_006DFF00);
        MessagePipe_send(pipe, &event);
    }
    if (!func_00207F84()) {
        func_002ABCA0(D_006A3318, 0.0f, 0.083f);
        func_002B8354(D_006A331C, 0.0f, 0.083f);
    } else {
        func_002C32F8(0);
    }
    func_0026CC74(0);
    func_00202DE8(self->slow ? 0.4f : 1.0f, 0.33f);
    func_003664E8();
    s32 i;
    for (i = 0; i < 10; ++i) {
        Name name;
        func_0037BDC8(&name, (String(D_006DFF10) + toString(i)).c_str(), D_006DFE70);
        if (name != NoName()) {
            func_00365DEC(&name);
            func_001E0D74(func_003704E8(func_001E11E8(D_006DFF18)), D_006DFF20, &name);
        }
    }
    for (i = 0; i < 10; ++i) {
        Name name;
        func_0037BDC8(&name, (String(D_006DFF30) + toString(i)).c_str(), D_006DFE70);
        if (name != NoName()) {
            func_00365E84(&name);
            func_001E0D74(func_003704E8(func_001E11E8(D_006DFF18)), D_006DFF40, &name);
        }
    }

    Settings settings;
    s128 groupLo = self->group.lo;
    s128 groupHi = self->group.hi;
    s128 directLo = self->direct.lo;
    bool empty = false;
    settings.group.lo = groupLo;
    s128 eq = m2c_ee_pceqw(directLo, 0);
    u64 packed = (u64)m2c_ee_ppach(0, eq);
    u64 inv;
    s32 low;
    /* matching device: the memory input keeps the upper group store in the delay slot. */
    asm("nor %0,$0,%1" : "=r"(inv) : "r"(packed));
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(inv), "m"(settings.group.hi));
    settings.group.hi = groupHi;
    if (low)
        empty = equalHalf(self->direct.hi, 0);
    s32 hasDirect = !empty;
    if (hasDirect) {
        settings.names[0] = self->direct;
    } else {
        settings.names[0] = self->names[0];
        settings.names[1] = self->names[1];
        settings.names[2] = self->names[2];
    }
    settings.flags[0] = 0;
    settings.y = self->y;
    settings.x = self->x;
    func_004DB1D8(self->player, &settings);
    func_00207924(0);
}
