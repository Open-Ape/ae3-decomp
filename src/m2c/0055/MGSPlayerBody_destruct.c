#include "common.h"

/* Layout inferred from the two handle releases and the reverse walk of four six-byte entries. */
typedef struct { u16 x, y; } Pos;
typedef struct {
    u8 pad[0x1C0];
    Pos position;
    u8 pad1C4[12];
    u8 entries[4][6];
#ifdef VERSION_SCPS_15096
    u8 pad1E8[0x56C];
#else
    u8 pad1E8[0x574];
#endif
    s32 first, second;
    u32 pad764;
    void *owned;
} State;
typedef struct { s128 lo, hi; } Name;

extern const Name D_00700B90;
void ***getSceneManager(void);
s32 SceneManager_find(void ***, const s128 *);
void Scene_deleteModel(void *, s32);
void _ZdlPv(void *);
s32 EffectHandle_isAlive(Pos *);
void EffectHandle_remove(u16 *);
void Puppet_destruct(void *);

/* Removes the two extra models, the footstep object and the lamp effect of the player, then the figure itself. */
void MGSPlayerBody_destruct(State *self)
{
    Name key;
    void ***context = getSceneManager();
    void *owner;
    u8 (*cursor)[6];
    Pos *position;

    key = D_00700B90;
    owner = (void *)SceneManager_find(context, &key.lo);
    if (self->first)
        Scene_deleteModel(owner, self->first);
    if (self->second)
        Scene_deleteModel(owner, self->second);
    _ZdlPv(self->owned);

    cursor = self->entries + 4;
    if ((u32)self + 0x1D0 != 0) {
        u8 (*begin)[6] = self->entries;
        for (;;) {
            /* matching device: keep the cursor and bound live at the loop head before the decrement. */
            __asm__ volatile("" : "+r"(cursor) : "r"(begin));
            if (begin == cursor)
                break;
            --cursor;
        }
    }
    position = &self->position;
    if (EffectHandle_isAlive(position))
        EffectHandle_remove(&position->x);
    Puppet_destruct(self);
}
