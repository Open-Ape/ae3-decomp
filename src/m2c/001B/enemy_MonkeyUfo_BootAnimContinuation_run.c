#include "common.h"

/* The two inputs to Puppet_replaceTexture are local copies of 32-byte records. */
typedef int Words __attribute__((vector_size(16)));
typedef struct { Words lo, hi; } Name;

/* Inferred from the count check and the offsets passed to the setup calls. */
typedef struct {
    u8 pad[0x38];
    s32 *entries;
    s32 count;
} Table;

typedef struct {
    u8 pad[0x34];
    void *body;
    u8 pad38[0x84 - 0x38];
    Table *table;
    u8 pad88[0x64C - 0x88];
    f32 x, y;
    s32 mode;
    u8 pad658[8];
    void **handler;
    u8 steps[0x6FC - 0x664];
    f32 scale;
    u8 pad700[0xC0];
    u8 data[0x88];
    u8 state[4];
} Object;

extern void ClutAnimation_setClip(void *, s32);
extern s32 enemy_ActionMachine_dispatch(void *, s32);
extern void Pulse_start(void *);
extern s32 Puppet_replaceTexture(void *, Name *, Name *);
extern f32 game_pictureTime;
extern u8 enemy_MonkeyUfo_BootTimerContinuation_vtable[];
extern Name D_006D50D0, D_006D50F0;
extern s8 D_00735050;
extern void *D_00735150;

/* Starts a half-second ascent at 40 units per second, activates the pulse and changes the texture and palette after
 * the hatch animation. */
void enemy_MonkeyUfo_BootAnimContinuation_run(s32 arg0, s32 arg1, Object *self)
{
    if (!D_00735050) {
        D_00735150 = enemy_MonkeyUfo_BootTimerContinuation_vtable;
        D_00735050 = 1;
    }
    Pulse_start(self->data);
    self->scale = game_pictureTime * 40.0f;
    self->y = 0.5f;
    self->x = 0.5f;
    self->mode = 1;
    self->handler = &D_00735150;
    enemy_ActionMachine_dispatch(self->steps, 3);

    Name second, first;
    Name *b = &second, *a = &first;
    *b = D_006D50D0;
    *a = D_006D50F0;
    Puppet_replaceTexture(self->body, &first, &second);

    Table *table = self->table;
    s32 id = table->count > 0 ? table->entries[0] : 0;
    ClutAnimation_setClip(self->state, id);
}
