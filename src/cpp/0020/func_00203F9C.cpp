/* Loads every "luc" script found in the script folder and, when one of them defines the expected version name,
 * calls its start function. Returns 1 when that call was made. Class and field names are inferred. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

struct FileIter;
/* A name of up to 32 characters. */
struct Name { u128 lo, hi; };
struct Args { const char *function, *argument, *end; };

extern "C" {
void func_0037C3B0() throw();
/* matching device: the script state is held as s32 here and as a pointer in the definition. */
void func_0021AA74(s32 state) throw();
const char *func_00203E54() throw();
void **func_00252E1C() throw();
const char *func_002559A0() throw();
s32 func_00252BC4(void **manager, FileIter *files, const char *folder, const char *extension) throw();
void func_0024DA28(FileIter *) throw();
void func_0024DAC0(FileIter *) throw();
s32 func_0024DBAC(FileIter *) throw();
s32 func_0024DBD0(FileIter *) throw();
const char *func_0024DBEC(FileIter *) throw();
void func_0024DC54(FileIter *) throw();
void *func_0024DC68(FileIter *) throw();
void func_0036CD2C(s32 *state) throw();
void func_0036CD6C(s32 *state) throw();
const char *func_0036CD84(s32 *state, void *data, s32 size, const char *name) throw();
/* matching device: the argument list is passed by value here and as a pointer in the definition; both reach the call the same way. */
void func_0036CE20(s32 *state, const char *format, Args args) throw();
Name func_0036CEEC(s32 *state, const char *key) throw();
extern const Name D_006DE130;
extern const char D_006DE150[], D_006DE158[], D_006DE170[], D_006DE180[];
}

/* Iterator over the files matching a folder and an extension. */
struct FileIter {
    void *entries;
    FileIter() { func_0024DA28(this); }
    ~FileIter() { func_0024DAC0(this); }
    s32 done() { return func_0024DBAC(this); }
    void next() { func_0024DC54(this); }
    void *data() { return func_0024DC68(this); }
    s32 size() { return func_0024DBD0(this); }
    const char *name() { return func_0024DBEC(this); }
};

/* Owner of one Lua state. */
struct Script {
    s32 state;
    Script() { func_0036CD2C(&state); }
    ~Script() { func_0036CD6C(&state); }
    void load(void *data, s32 size, const char *name) { func_0036CD84(&state, data, size, name); }
    Name global(const char *key) { return func_0036CEEC(&state, key); }
};

static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(__int128_t)0, (Halves)mask);
    __int128_t wide = (__int128_t)packed;
    u64 differs = ~(u64)wide;
    s32 result;
    /* matching device: test for zero without folding the comparison into the caller's branch. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(differs));
    return result;
}

static inline bool operator==(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}

extern "C" s32 func_00203F9C()
{
    bool loaded = false;
    func_0037C3B0();
    Script script;
    func_0021AA74(script.state);
    FileIter files;
    func_00252BC4(func_00252E1C(), &files, func_002559A0(), D_006DE150);
    for (; !files.done(); files.next()) {
        loaded = true;
        script.load(files.data(), files.size(), files.name());
    }
    if (loaded) {
        Name version = script.global(D_006DE158);
        Name expected;
        expected = D_006DE130;
        if (version == expected) {
            Args args = {D_006DE170, func_00203E54(), 0};
            func_0036CE20(&script.state, D_006DE180, args);
            return 1;
        }
    }
    return 0;
}
