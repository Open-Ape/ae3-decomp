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

extern f32 D_00635488;
extern Entry D_00695FE0[];
extern void func_002F7CE4(State *);
extern u8 func_002F7F94(u8 *, s32);
extern s32 func_002F7FA0(State *, s32);

/* matching device: -fno-cse-skip-blocks preserves the two table lookups. */
s32 func_002F80D0(State *s)
{
    s32 i;
    s->elapsed += D_00635488;
    s->age += D_00635488;
    func_002F7CE4(s);
    for (i = 0; D_00695FE0[i].type != 3; i++) {
        Entry *entry = &D_00695FE0[i];
        if (entry->type == 1 || entry->type == 2) {
            f32 limit = 2.0f;
            /* matching device: share the comparison value across both calls. */
            __asm__("" : "+f"(limit));
            if ((entry->x == limit || !func_002F7F94((u8 *)s, 0)) &&
                (entry->y == limit || !func_002F7F94((u8 *)s, 1)))
                continue;
        }
        if (D_00695FE0[i].type == 2) {
            if (!func_002F7FA0(s, s->previous) || s->age > 0.6f)
                continue;
        }
        /* matching device: set up the receiver before the index. */
        register State *state asm("a0") = s;
        /* matching device: keep the receiver in a0 at the branch join. */
        __asm__("" : "+r"(state));
        if (func_002F7FA0(state, i)) {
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
