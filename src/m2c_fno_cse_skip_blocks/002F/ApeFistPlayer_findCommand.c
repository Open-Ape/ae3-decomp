#include "common.h"

/* Field names follow the table tests and elapsed-time updates. */
typedef struct {
    s32 type;
    f32 x, pad, y;
    u8 tail[0x14];
} Entry;

typedef struct {
    u8 pad[0x2D6C];
    s32 current;
    f32 elapsed;
    s32 previous;
    f32 age;
} State;

extern f32 game_pictureTime;
extern Entry D_00695FE0[];
extern void ApeFistPlayer_readSticks(State *);
extern u8 ApeFistPlayer_hasStickChanged(u8 *, s32);
extern s32 ApeFistPlayer_matchesCommand(State *, s32);

/* Reads the sticks and returns the table row of the fighting command they give, including rows that need the same push
 * twice within 0.6 seconds. */
/* matching device: -fno-cse-skip-blocks preserves the two table lookups. */
s32 ApeFistPlayer_findCommand(State *s)
{
    s32 i;
    s->elapsed += game_pictureTime;
    s->age += game_pictureTime;
    ApeFistPlayer_readSticks(s);
    for (i = 0; D_00695FE0[i].type != 3; i++) {
        Entry *entry = &D_00695FE0[i];
        if (entry->type == 1 || entry->type == 2) {
            f32 limit = 2.0f;
            /* matching device: share the comparison value across both calls. */
            __asm__("" : "+f"(limit));
            if ((entry->x == limit || !ApeFistPlayer_hasStickChanged((u8 *)s, 0)) &&
                (entry->y == limit || !ApeFistPlayer_hasStickChanged((u8 *)s, 1)))
                continue;
        }
        if (D_00695FE0[i].type == 2) {
            if (!ApeFistPlayer_matchesCommand(s, s->previous) || s->age > 0.6f)
                continue;
        }
        /* matching device: set up the receiver before the index. */
        register State *state asm("a0") = s;
        /* matching device: keep the receiver in a0 at the branch join. */
        __asm__("" : "+r"(state));
        if (ApeFistPlayer_matchesCommand(state, i)) {
            if (&D_00695FE0[s->current] != &D_00695FE0[i]) {
                s->previous = s->current;
                s->age = s->elapsed;
                s->current = i;
                s->elapsed = 0;
            }
            break;
        }
    }
    return i;
}
