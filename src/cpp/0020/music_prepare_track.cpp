/* Prepares the music manager for a record's track: picks the mode from the record name, opens the track when the
   manager is idle and starts it on request. Field and method names are inferred. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* Zero when every lane of a pceqw result is set. */
static inline s64 MismatchBits(v4si eq)
{
    __int128_t w = (__int128_t)__builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)eq);
    return ~(s64)w;
}

static inline bool Eq128(v4si a, v4si b)
{
    s64 inverted = MismatchBits(__builtin_mips5900_pceqw(a, b));
    s32 r;
    /* matching device: sltiu written directly so the flag is not folded into the branch. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(inverted));
    return r;
}

static inline s32 Same128(v4si a, v4si b)
{
    s64 r = MismatchBits(__builtin_mips5900_pceqw(a, b)) == 0;
    s32 flag;
    /* matching device: hide the flag's origin so the compare is not folded into the branch. */
    __asm__("" : "=r"(flag) : "0"(r));
    return flag;
}

union Quad {
    v4si v;
    s128 q;
};

/* 32-byte track name, handled as two quadwords. */
struct Name {
    Quad a, b;

    Name() { b.q = (__int128_t)0; a.q = (__int128_t)0; }
    Name(const Name &o)
    {
        a.v = o.a.v;
        b.v = o.b.v;
    }

    /* Assigned as plain quadwords: a union access would conflict with the float stores around it. */
    Name &operator=(const Name &o)
    {
        *(s128 *)&a = *(const s128 *)&o.a;
        *(s128 *)&b = *(const s128 *)&o.b;
        return *this;
    }

    bool is(Name o) const
    {
        bool same;
        if (Same128(a.v, o.a.v)) {
            v4si key = o.b.v;
            s32 second = Same128(b.v, key);
            same = second;
            /* matching device: keep both inputs live so the result gets its own register. */
            __asm__("" : : "r"(second), "r"(key));
        } else {
            same = false;
        }
        return same;
    }

    bool empty() const { return Eq128(a.v, (v4si)(__int128_t)0) && Eq128(b.v, (v4si)(__int128_t)0); }
};

extern "C" {
s32 func_0037052C(s32);
s32 func_00362B2C(const Name *, s32);
void func_00362C94(s32);
}

struct Music {
    s32 mode;
    s32 state;
    u8 pad08[8];
    Name name;
    s32 handle;
    bool playing;
    u8 pad35[3];
    s32 result;
    u8 notified;
    u8 pad3D[0xF];
    f32 unk4C, unk50;
    u8 pad54[4];
    u8 unk58;
    u8 pad59[3];
    f32 unk5C;

    void open(const Name &next)
    {
        playing = false;
        unk4C = unk50 = unk5C = 1.0f;
        name = next;
        if (!(u8)func_0037052C(handle) && !next.empty()) {
            handle = func_00362B2C(&next, 1);
        }
    }

    void play()
    {
        if (!playing) {
            func_00362C94(handle);
            playing = true;
        }
    }
};

extern "C" {
extern const u8 D_006354FB;
extern Music *D_006477E8;
extern s32 D_006981D0;
extern Name D_006DE0A0; /* "boss4_a" */
Name func_002029C0(const Name *id);
bool func_00202A8C(const Name *id);
u8 func_00202B78(const Name *id);
s32 func_003695E4(s32);
}

extern "C" void func_00203460(const Name *id, u8 play)
{
    /* matching device: the first call reuses the incoming argument register without a new copy. */
    register const Name *arg asm("a0") = id;

    if (id->is(D_006DE0A0)) {
        D_006477E8->mode = 2;
    } else if (func_00202A8C(arg)) {
        D_006477E8->mode = 1;
    } else {
        D_006477E8->mode = 0;
    }
    if (D_006354FB || D_006477E8->state) {
        return;
    }
    if (D_006477E8->mode != 2) {
        D_006477E8->open(func_002029C0(id));
    } else {
        func_003695E4(D_006981D0);
        D_006477E8->notified = 1;
    }
    if (play) {
        D_006477E8->play();
        D_006477E8->state = 1;
    } else {
        D_006477E8->state = 2;
    }
    D_006477E8->unk58 = func_00202B78(id);
}
