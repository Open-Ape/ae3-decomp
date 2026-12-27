/* Switches the music manager to the track of a record: finishes a pending transition, closes the old track when the
   name changed and opens (and if needed starts) the new one. Field and method names are inferred. */
#include "common.h"
#include "name_compare.h"

union Quad {
    u128 v;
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
    bool empty() const { return emptyName(a.v) && emptyName(b.v); }
};

extern "C" {
s32 SHandle_isAlive(s32);
s32 bgm_loadForArea(const Name *, s32);
void bgm_play(s32);
void bgm_stop(s32, s32);
void bgm_unload(s32);
void bgm_kill(s32);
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

    bool holds(const Name &o) const { return sameName(name.a.v, o.a.v) && sameName(name.b.v, o.b.v); }
    bool differs(const Name &o) const { return !holds(o); }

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

    void close()
    {
        if (playing) {
            bgm_stop(handle, 0);
            playing = false;
        }
        bgm_unload(handle);
        bgm_kill(handle);
        name = Name();
        handle = 0;
    }
};

extern "C" {
extern const u8 preference_disable_bgm;
extern Music *D_006477E8;
Name area_getMusicName(s32 id);
s32 player_wearsCostume(void);
void music_startCostume(void);
void music_endCostume(void);
void music_resumeGenieDance(void);
void music_endGenieDance(void);
}

extern "C" void music_enterArea(s32 id)
{
    if (preference_disable_bgm) {
        return;
    }
    if (D_006477E8->state == 3) {
        if (player_wearsCostume()) {
            music_startCostume();
        } else {
            music_endCostume();
        }
    }
    if (D_006477E8->state == 7) {
        music_resumeGenieDance();
    }
    if (D_006477E8->state == 6) {
        music_endGenieDance();
    }
    Name next = area_getMusicName(id);
    if (D_006477E8->differs(next)) {
        D_006477E8->close();
        D_006477E8->open(next);
        if (D_006477E8->state == 1 || D_006477E8->state == 8 || D_006477E8->mode == 1) {
            D_006477E8->play();
        }
    }
}
