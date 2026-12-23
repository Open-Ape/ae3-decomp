#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline bool Eq128(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(__int128_t)0, (Halves)mask);
    __int128_t wide = (__int128_t)packed;
    u64 low = wide;
    s32 result;
    u64 inverted = ~low;
    /* matching device: reduce the packed comparison to a flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

/* Same comparison; the 64-bit flag and its 32-bit copy share one register. */
static inline bool Eq128Shared(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(__int128_t)0, (Halves)mask);
    __int128_t wide = (__int128_t)packed;
    u64 low = wide;
    /* matching device: write the 64-bit flag to t7 and read it back as 32 bits, without a copy. */
    register u64 flag asm("t7") = ~low < 1;
    register s32 result asm("t7");
    return result;
}

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
    bool matchesShared(const Name &o) const
    {
        return Eq128Shared(a, o.a) && Eq128(b, o.b);
    }
};

/* Layouts inferred from the 32-byte command lines and the store offsets. */
struct Script {
    u8 pad[0x54];
    s32 count, unknown;
    char (*lines)[32];
};
struct State {
    u8 pad0[0x7C8];
    u8 track[0x9C8 - 0x7C8];
    f32 speed, turn, wait;
    u8 pad9D4[0xA31 - 0x9D4];
    bool flag;
};
struct Self {
    void *owner;
    State *state;
};

extern "C" {
extern const Name D_006D1F90, D_006D1FB0, D_006D1FD0, D_006D1FF0;
extern f32 D_00635488;
Name Octaword_fromText(const char *) throw();
char *strcpy(char *, const char *);
f32 atoff(const char *);
s32 func_00187E30(char *, char **, s32);
s32 func_00181BD0(void *);
/* matching device: the result of this call is not used here. */
void func_00182D50(void *, s32);
}

static inline bool HasFirst(const Name &key, const Name &name, s32 count)
{
    bool found = false;
    if (key.matchesShared(name)) {
        /* matching device: the empty asm keeps the branch around the flag. */
        if (count < 2)
            __asm__("");
        else
            found = true;
    }
    return found;
}

static inline bool HasValue(const Name &key, const Name &name, s32 count)
{
    bool found = false;
    if (key == name) {
        /* matching device: the empty asm keeps the branch around the flag. */
        if (count < 2)
            __asm__("");
        else
            found = true;
    }
    return found;
}

extern "C" void func_00196C6C(Self *self, Script *script)
{
    for (s32 i = 0; i < script->count; ++i) {
        /* The parser receives 32 even though the frame reserves eight pointers. */
        char line[32];
        char *args[8];
        strcpy(line, script->lines[i]);
        s32 count = func_00187E30(line, args, 32);
        if (count > 0) {
            Name key = Octaword_fromText(args[0]);
            Name name;
            name = D_006D1F90;
            if (HasFirst(key, name, count)) {
                self->state->speed = atoff(args[1]) * D_00635488;
                continue;
            }
            name = D_006D1FB0;
            if (HasValue(key, name, count)) {
                self->state->turn = __builtin_fabsf(atoff(args[1]) * D_00635488);
                continue;
            }
            name = D_006D1FD0;
            if (key == name) {
                if (func_00181BD0(self->state->track)) {
                    func_00182D50(self->state, 3);
                    f32 *wait = &self->state->wait;
                    *wait = count >= 2 ? atoff(args[1]) : 50.0f;
                }
                continue;
            }
            name = D_006D1FF0;
            if (key == name)
                self->state->flag = true;
        }
    }
}
