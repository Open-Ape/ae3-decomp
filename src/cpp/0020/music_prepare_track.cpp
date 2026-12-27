/* Prepares the music manager for a record's track: picks the mode from the record name, opens the track when the
   manager is idle and starts it on request. Field and method names are inferred. */
#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* Zero when every lane of a pceqw result is set. */
static inline s64 MismatchBits(v4si eq)
{
    __int128_t w = (__int128_t)__builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)eq);
    return ~(s64)w;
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

    bool empty() const { return emptyName((u128)a.v) && emptyName((u128)b.v); }
};

extern "C" {
s32 SHandle_isAlive(s32);
s32 bgm_loadForArea(const Name *, s32);
void bgm_play(s32);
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
        if (!(u8)SHandle_isAlive(handle) && !next.empty()) {
            handle = bgm_loadForArea(&next, 1);
        }
    }

    void play()
    {
        if (!playing) {
            bgm_play(handle);
            playing = true;
        }
    }
};

extern "C" {
extern const u8 preference_disable_bgm;
extern Music *D_006477E8;
extern s32 D_006981D0;
extern Name D_006DE0A0; /* "boss4_a" */
Name area_getMusicName(const Name *id);
bool music_isBossArea(const Name *id);
u8 music_isOrdinaryArea(const Name *id);
s32 SpuCache_requestExchange(s32);
}

extern "C" void music_prepare(const Name *id, u8 play)
{
    /* matching device: the first call reuses the incoming argument register without a new copy. */
    register const Name *arg asm("a0") = id;

    if (id->is(D_006DE0A0)) {
        D_006477E8->mode = 2;
    } else if (music_isBossArea(arg)) {
        D_006477E8->mode = 1;
    } else {
        D_006477E8->mode = 0;
    }
    if (preference_disable_bgm || D_006477E8->state) {
        return;
    }
    if (D_006477E8->mode != 2) {
        D_006477E8->open(area_getMusicName(id));
    } else {
        SpuCache_requestExchange(D_006981D0);
        D_006477E8->notified = 1;
    }
    if (play) {
        D_006477E8->play();
        D_006477E8->state = 1;
    } else {
        D_006477E8->state = 2;
    }
    D_006477E8->unk58 = music_isOrdinaryArea(id);
}
