#include "common.h"

struct File { void *entries; u8 pad[12]; };
extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_0024DC84(File *, const char *);
s32 func_0024DC9C(File *, const char *);
}

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)mask);
    u128 full = (u128)packed;
    u64 n = ~(u64)full;
    s32 result;
    /* matching device: test all 64 bits before converting to a Boolean. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

/* matching device: hold every step of the upper comparison in t7. */
static inline s32 equalHigh(u128 a, u128 b)
{
    register Words mask asm("t7") = __builtin_mips5900_pceqw((Words)a, (Words)b);
    register s32 result asm("t7");
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

struct Name {
    u128 lo, hi;

    static inline s32 equalFirst(u128 a, u128 b, const Name &x, const Name &y)
    {
        Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
        Halves packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)mask);
        u128 full = (u128)packed;
        u64 n;
        s32 result;
        /* matching device: schedule the inversion between the stores of the two names. */
        __asm__("nor %0,$0,%1" : "=r"(n) : "r"(full));
        /* matching device: finish both stores before the test and clear t5 after it. */
        __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n), "m"(x), "m"(y) : "t5");
        return result;
    }

    /* The first test of the chain. The others use the plain operator. */
    bool first(const Name &k) const
    {
        s32 low = equalFirst(lo, k.lo, *this, k);
        /* matching device: keep the result in t5 and return it through t7. */
        register s32 r asm("t5") = 0;
        if (low) {
            /* matching device: write the Boolean straight into t5. */
            __asm__("sltu %0,$0,%1" : "=r"(r) : "r"(equalHigh(hi, k.hi)));
        }
        register s32 shown asm("t7") = (u8)r;
        return shown;
    }

    bool operator==(const Name &k) const { return equal(lo, k.lo) && equal(hi, k.hi); }
};

/* Names and layouts are inferred from the calls and stores. */
struct Options { u8 initial; s32 mode; bool enabled, start; s32 index; };
struct Frame {
    Name stage, a, b, c, d, e, f;
    Options options;
    File file;
};
struct Manager { void *data; };
struct Owner { s32 first; Manager *manager; u8 flag; };
struct Group { u8 pad[0x38]; s32 active; };
struct Info { u8 pad[0x68]; Name *name; };
struct Archive { s32 a, b; };

extern "C" {
const char *func_002559A0();
void func_0026F0A0();
/* matching device: the definition returns an unsigned byte. Retail tests the whole register. */
s32 func_00207F84();
void func_00290630(s32);
void func_002856A8();
void func_00272294(Manager *, s32);
void func_00238A00();
void func_00238AE8(Owner *);
void *func_00281870();
Group *func_002818B8(void *, Name *);
void func_0026706C(const char *);
void func_0021ED30();
void func_004F0A5C(s32);
void func_0021F8D0(void *, Manager *);
void func_0030C798(Manager *, s32);
void func_00238EF4();
void func_00316D50();
void MonkeyDB_construct(Archive *, s32, s32, s32);
void func_00189CA4();
void func_00366010();
void func_002EAEA4();
void func_00291588();
void func_00291918();
void func_0029D148();
void func_002929D8();
/* matching device: the definition takes no argument. Retail passes the stage name. */
void func_0026CB60(Name *);
Name *func_00207F78();
void func_002A1010();
void func_0020B7D0();
void func_00209134();
void EntityTable_create();
void func_00234EA8();
void func_00286EA4(s32);
void func_001656F4(s32);
void func_0020C5CC(s32);
void func_00363260(f32);
/* matching device: the definition takes the same address as an integer. */
Info *func_00290F68(Name *);
void func_00364890(Name *);
const char *func_00159C20();
s32 sprintf(char *, const char *, ...);
/* matching device: the definition takes the name by value. Retail passes the address of the local copy. */
void func_001EA018(Name *, s32, s32);
s32 func_002384A8();
void func_00284230(Options *);
extern Manager *D_00649D60, *D_00696C80;
extern Owner D_00647C98;
extern void *D_00647B80;
extern Archive *D_0064968C;
extern u8 D_006354D0, D_006354F7;
extern const Name D_006E7260;
extern Name D_006E7280, D_006E72A0, D_006E72C0, D_006E72E0;
extern Name D_006E7300, D_006E7320;
extern const Name D_006E7340, D_006E7360;
extern const char D_006E7380[], D_006E7388[], D_006E7398[], D_006E73A8[];
extern const char D_006E73B8[], D_006E73C8[], D_006E73D8[];
#ifdef VERSION_SCPS_15096
extern const char D_JP_006C4C98[];
#endif
}

/* The two archive reads finish before the name address is formed. */
static inline void load(Name &k, s32 p, s32 n) { func_001EA018(&k, p, n); }

extern "C" void func_0022D7B4()
{
    Frame f;
    func_0024DA28(&f.file);
    void **mgr = func_00252E1C();
    func_00252BC4(mgr, &f.file, func_002559A0(), D_006E7380);
    func_0026F0A0();
    func_00290630(func_00207F84());
    func_002856A8();
    s32 data = func_0024DC84(&f.file, D_006E7388);
    Manager *m = new Manager;
    func_00272294(m, data);
    D_00649D60 = m;
    func_00238A00();
    D_00647C98.manager = D_00649D60;
    D_00647C98.flag = 0;
    func_00238AE8(&D_00647C98);
    void *table = func_00281870();
    f.stage = D_006E7260;
    func_002818B8(table, &f.stage)->active = 1;
    func_0026706C(func_002559A0());
    func_0021ED30();
    func_004F0A5C(func_0024DC84(&f.file, D_006E7398));
    func_0021F8D0(D_00647B80, D_00649D60);
    s32 data2 = func_0024DC84(&f.file, D_006E73A8);
    Manager *other = new Manager;
    func_0030C798(other, data2);
    D_00696C80 = other;
    func_00238EF4();
    func_00316D50();
    s32 address = func_0024DC84(&f.file, D_006E73B8);
    s32 size = func_0024DC9C(&f.file, D_006E73B8);
    Archive *archive = new Archive;
    MonkeyDB_construct(archive, address, size, 0);
    D_0064968C = archive;
    func_00189CA4();
    if (func_00207F84()) {
        func_00366010();
        func_002EAEA4();
    } else {
        func_00291588();
        func_00291918();
        func_0029D148();
        func_002929D8();
        func_0026CB60(func_00207F78());
    }
    func_002A1010();
    func_0020B7D0();
    func_00209134();
    EntityTable_create();
    func_00234EA8();

    f.stage = *func_00207F78();
    s32 enabled = 0;
    if ((f.a = D_006E7280, f.stage.first(f.a)) ||
        (f.b = D_006E72A0, f.stage == f.b) ||
        (f.c = D_006E72C0, f.stage == f.c) ||
        (f.d = D_006E72E0, f.stage == f.d) ||
        (f.e = D_006E7300, f.stage == f.e) ||
        (f.f = D_006E7320, f.stage == f.f))
        enabled = 1;
    func_00286EA4(enabled);
    func_001656F4(0);
    func_0020C5CC(1);
    func_00363260(250.0f);
    f.f = *func_00290F68(func_00207F78())->name;
    func_00364890(&f.f);
#ifdef VERSION_SCPS_15096
    f.f = D_006E7340;
    s32 p = func_0024DC84(&f.file, D_JP_006C4C98);
    func_001EA018(&f.f, p, func_0024DC9C(&f.file, D_JP_006C4C98));
#else
    if (D_006354D0) {
        char *name = (char *)&f.f;
        sprintf(name, D_006E73C8, func_00159C20());
        f.e = D_006E7340;
        load(f.e, func_0024DC84(&f.file, name), func_0024DC9C(&f.file, name));
    } else {
        f.f = D_006E7360;
        s32 p = func_0024DC84(&f.file, D_006E73D8);
        func_001EA018(&f.f, p, func_0024DC9C(&f.file, D_006E73D8));
    }
#endif
#ifndef VERSION_SCPS_15096
    bool disabled = D_006354F7 || func_002384A8();
#endif
    f.options.initial = 0;
#ifdef VERSION_SCPS_15096
    f.options.mode = 1;
    f.options.enabled = true;
#else
    f.options.enabled = !disabled;
    f.options.mode = 1;
#endif
    f.options.start = true;
    f.options.index = 0;
    func_00284230(&f.options);
    func_0024DAC0(&f.file);
}
