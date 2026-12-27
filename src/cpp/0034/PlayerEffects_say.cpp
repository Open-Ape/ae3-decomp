/* Plays a voice line. A line that is already playing is only replaced by one of the same or a better rank. */
#include "common.h"
#include "voice_line.h"

typedef int v4si __attribute__((vector_size(16)));

namespace {

/* Layouts and names inferred from the accesses below. The line and the rank are enums because their stores do
   not alias the plain integer time. */
enum Cue { CUE_NONE = -1, CUE_FIRST = 0 };
enum Rank { RANK_NONE = -1, RANK_HIGH = 1, RANK_LOW = 2 };

struct Name { u128 lo, hi; };
struct Line { const u8 *text; s32 rank; };
struct Playing { s32 id; Cue line; Rank rank; s32 time; };
struct Voice {
    u8 pad[0x1C];
    s32 remaining; /* the repeats that the echo of PlayerEffects_sayWithEcho still has to play */
};

/* matching device: pmaxw, pminw and the low word of their result (sll x,x,0) have no C form. */
static inline s32 clamp(s32 v, s32 low, s32 high)
{
    v4si r, s;
    asm("pmaxw %0,%1,%2" : "=r"(r) : "r"(v), "r"(low));
    asm("sll %0,%1,0" : "=r"(v) : "r"(r));
    asm("pminw %0,%1,%2" : "=r"(s) : "r"(v), "r"(high));
    asm("sll %0,%1,0" : "=r"(v) : "r"(s));
    return v;
}

static inline s32 less(s32 a, s32 b) { return a < b; }

}

extern "C" {
extern Playing D_006975A0;
/* the rank and time fields of D_006975A0, read through their own symbols */
extern s32 D_006975A8, D_006975AC;
extern Line D_00697240[][VOICE_LINES];
extern const u8 *D_00697560[];
extern const u8 *D_00697580[];
extern s32 D_006981D8;
extern f32 game_pictureRate;
extern const char D_007121A0[];
s32 player_getCharacter();
s32 player_getCostume();
s32 SoundBdLoader_isGroupDone(s32, const char *);
void sound_stop(s32, s32);
void Octaword_fromText(Name *, const u8 *);
s32 sound_play(const Name *);

void PlayerEffects_say(Voice *self, s32 line)
{
    u8 text[64];
    if (line == -1)
        return;
    s32 row = player_getCharacter();
    s32 index = clamp(line, 0, VOICE_LINES - 1);
    const u8 *name;
    s32 rank;
    if (index < NAMED_VOICE_LINES) {
        Line *entry = &D_00697240[row][index];
        name = entry->text;
        rank = entry->rank;
    } else {
        if (!SoundBdLoader_isGroupDone(D_006981D8, D_007121A0))
            return;
        s32 kind = index - NAMED_VOICE_LINES;
        u8 *p = text;
        *p++ = 'p';
        const u8 *s = D_00697560[player_getCostume()];
        for (s32 c = *s; c; c = *s) {
            s++;
            *p++ = c;
        }
        *p++ = '_';
        const u8 *t = D_00697580[kind];
        for (s32 c = *t; c; c = *t) {
            t++;
            *p++ = c;
        }
        *p = 0;
        rank = 1;
        if (kind)
            rank = 2;
        name = text;
    }
    s32 play = 0;
    if (self->remaining <= 0) {
        if (!D_006975AC || (D_006975AC > 0 && rank < D_006975A8)) {
            play = 1;
        } else {
            Playing *old = &D_006975A0;
            if (old->line != line)
                play = !less(old->rank, rank);
        }
    }
    if (play) {
        Playing *now = &D_006975A0;
        sound_stop(D_006975A0.id, 1);
        D_006975A0.id = 0;
        Name key;
        Octaword_fromText(&key, name);
        D_006975A0.id = sound_play(&key);
        now->rank = (Rank)rank;
        now->line = (Cue)line;
        D_006975AC = (s32)(game_pictureRate * 0.65f);
    }
}
}
