#include "m2c_ee_packed.h"

static inline s32 equal(s128 a, s128 b)
{
    s32 result;
    m2c_ee_v4si words = __builtin_mips5900_pceqw((m2c_ee_v4si)a, (m2c_ee_v4si)b);
    /* matching device: reduce the four word results to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(words));
    return result;
}

/* A stage name of up to 32 characters, compared 16 bytes at a time. */
struct Name {
    s128 q[2];
    Name() { q[0] = 0; q[1] = 0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
    Name &operator=(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; return *this; }
    operator const char *() const { return (const char *)this; }
    bool operator==(const Name &o) const { return equal(q[0], o.q[0]) && equal(q[1], o.q[1]); }
    bool isEmpty() const { return equal(q[0], 0) && equal(q[1], 0); }
};

struct Entry {
    Name name;
    u8 pad20[0x50];
};

struct EntryList {
    u8 pad[0x20];
    Entry *entries;
    s32 count;
    const Entry &at(s32 i) const { return entries[i]; }
};

/* Each row holds a stage name and the name of the stage that follows it. */
struct Sequence {
    const char *rows[11][2];
};

extern "C" {
extern const Name D_006F9170, D_006F9190, D_006F91B0;
extern const char D_006F91D0[];
extern const Sequence D_006F9270;
Name func_002BD5B4();
EntryList *func_00290E3C(Name);
Name Octaword_fromText(const char *);
void func_002CF14C(const Name &, s32);
s32 strcmp(const char *, const char *);
}

/* Returns the name that follows the current stage in the list, or an empty name at its end. */
extern "C" Name func_002BD604()
{
    Name current = func_002BD5B4();
    if (func_002BD5B4().isEmpty())
        return D_006F9170;
    if (strcmp(func_002BD5B4(), D_006F91D0) == 0)
        return D_006F9190;
    EntryList *list = func_00290E3C(D_006F91B0);
    for (s32 i = 0; i < list->count - 1; i++) {
        if (current == list->at(i).name)
            return list->at(i + 1).name;
    }
    return Name();
}

/* Starts the stage that follows the current one. Returns 1 when there is none. */
extern "C" s32 func_002BD784()
{
    s32 mode = 1;
    Name current = func_002BD5B4();
    Name next;
    Sequence sequence = D_006F9270;
    if (func_002BD5B4().isEmpty()) {
        mode = 3;
        next = Octaword_fromText(sequence.rows[0][1]);
    }
    for (s32 i = 0; i < 11; i++) {
        if (strcmp(sequence.rows[i][0], current) == 0) {
            next = Octaword_fromText(sequence.rows[i][1]);
            break;
        }
    }
    if (next.isEmpty())
        return 1;
    func_002CF14C(next, mode);
    return 0;
}
