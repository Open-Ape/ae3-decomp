/* Switches the music manager to the track of a record: finishes a pending transition, closes the old track when the
   name changed and opens (and if needed starts) the new one. Field and method names are inferred. */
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

union Quad {
    v4si v;
    s128 q;
};

/* 32-byte track name, handled as two quadwords. */
struct Name {
    Quad a, b;

    Name() { b.q = (__int128_t)0; a.q = (__int128_t)0; }
    Name(const Name &o) { a = o.a; b = o.b; }

    /* Assigned as plain quadwords: a union access would conflict with the float stores around it. */
    Name &operator=(const Name &o)
    {
        *(s128 *)&a = *(const s128 *)&o.a;
        *(s128 *)&b = *(const s128 *)&o.b;
        return *this;
    }
    bool empty() const { return Eq128(a.v, (v4si)(__int128_t)0) && Eq128(b.v, (v4si)(__int128_t)0); }
};

extern "C" {
s32 func_0037052C(s32);
s32 func_00362B2C(const Name *, s32);
void func_00362C94(s32);
void func_00362D14(s32, s32);
void func_00362C1C(s32);
void func_00363028(s32);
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

    bool holds(const Name &o) const { return Eq128(name.a.v, o.a.v) && Eq128(name.b.v, o.b.v); }
    bool differs(const Name &o) const { return !holds(o); }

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

    void close()
    {
        if (playing) {
            func_00362D14(handle, 0);
            playing = false;
        }
        func_00362C1C(handle);
        func_00363028(handle);
        name = Name();
        handle = 0;
    }
};

extern "C" {
extern const u8 D_006354FB;
extern Music *D_006477E8;
Name func_002029C0(s32 id);
s32 func_0020299C(void);
void func_00203A74(void);
void func_002038A8(void);
void func_00203D90(void);
void func_00203B60(void);
}

extern "C" void func_00202F20(s32 id)
{
    if (D_006354FB) {
        return;
    }
    if (D_006477E8->state == 3) {
        if (func_0020299C()) {
            func_00203A74();
        } else {
            func_002038A8();
        }
    }
    if (D_006477E8->state == 7) {
        func_00203D90();
    }
    if (D_006477E8->state == 6) {
        func_00203B60();
    }
    Name next = func_002029C0(id);
    if (D_006477E8->differs(next)) {
        D_006477E8->close();
        D_006477E8->open(next);
        if (D_006477E8->state == 1 || D_006477E8->state == 8 || D_006477E8->mode == 1) {
            D_006477E8->play();
        }
    }
}
