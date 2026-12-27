#include "common.h"
#include "name_compare.h"

/* Same comparison; the 64-bit flag and its 32-bit copy share one register. */
static inline bool Eq128Shared(u128 a, u128 b)
{
    u64 low = equalWords(a, b);
    /* matching device: write the 64-bit flag to t7 and read it back as 32 bits, without a copy. */
    register u64 flag asm("t7") = ~low < 1;
    register s32 result asm("t7");
    return result;
}

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
    bool matchesShared(const Name &o) const
    {
        return Eq128Shared(a, o.a) && sameName(b, o.b);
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
extern f32 game_pictureTime;
Name Octaword_fromText(const char *) throw();
char *strcpy(char *, const char *);
f32 atoff(const char *);
s32 enemy_splitWords(char *, char **, s32);
s32 EnemyGenerator_countFree(void *);
/* matching device: the result of this call is not used here. */
void zak_gen_Machine_dispatch(void *, s32);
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

/* Carries out the texts of a path node: sets target speed and acceleration, requests generation if an enemy may still
 * come, or marks the path for a restart. */
extern "C" void SkyGeneratorPathSource_runNodeCommands(Self *self, Script *script)
{
    for (s32 i = 0; i < script->count; ++i) {
        /* The parser receives 32 even though the frame reserves eight pointers. */
        char line[32];
        char *args[8];
        strcpy(line, script->lines[i]);
        s32 count = enemy_splitWords(line, args, 32);
        if (count > 0) {
            Name key = Octaword_fromText(args[0]);
            Name name;
            name = D_006D1F90;
            if (HasFirst(key, name, count)) {
                self->state->speed = atoff(args[1]) * game_pictureTime;
                continue;
            }
            name = D_006D1FB0;
            if (HasValue(key, name, count)) {
                self->state->turn = __builtin_fabsf(atoff(args[1]) * game_pictureTime);
                continue;
            }
            name = D_006D1FD0;
            if (key == name) {
                if (EnemyGenerator_countFree(self->state->track)) {
                    zak_gen_Machine_dispatch(self->state, 3);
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
