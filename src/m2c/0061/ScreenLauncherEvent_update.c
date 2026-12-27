#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
#include "game/scripts/ScreenLauncherEvent.h"
void entities_setRunningKinds(s32);
void entities_clearRunsAlways(void);
void **getPlayer(void);
void *Placeholder_getMatrix(void *, void *);
/* The wrapper forwards the second argument to the name lookup. */
void *PlaceholderTable_find(void *, const void *);
void *Matrix_invert(void *, void *);
void Octaword_fromText(void *, const void *);
s32 sound_play(const void *);
void guide_hide(void);
void StationCommentSlot_update(s32 **);
s32 StationCommentSlot_isRunning(s32 *);
void Matrix_construct(void *);
void *Matrix_multiply(void *, void *, void *);
/* matching device: preserve the receiver in a0 at this call. */
void stationCamera_requestSwitch(void *);
extern void *stagePlaceholders;
extern s128 D_0071DAB0; /* "player" */
extern s128 D_0071DDD0;
extern s128 D_0071DDE0; /* "main_player" */
extern M2C_UNK D_0071DDF0;

static inline void **player(void **obj) {
    return ((Entity *)obj)->vtable->query((Entity *)obj, D_0071DAB0);
}
s32 ScreenLauncherEvent_update(ScreenLauncherEvent *self) {
    u8 sp[0x120] __attribute__((aligned(16)));
    void *matrix;
    void *handle;
    void *item;
    void **playerObject;
    void **context;
    Entity *targetContext;
    MainPlayerPart *target;
    void **firstContext, **secondContext;
    void *owner;

    handle = (u8 *)self + 0x40;
    guide_hide();
    self->unknown_10 = (u64) (self->unknown_10 + 1);
    if (StationCommentSlot_isRunning(handle)) {
        StationCommentSlot_update(handle);
        return 1;
    }
    if (!*(_Bool *)&self->unknown_C && !*(_Bool *)&self->unknown_D) {
        M2C_FIELD(self->unknown_8, _Bool *, 5) = 1;
        *(_Bool *)&self->unknown_C = 1;
        return 1;
    }
    if (!*(_Bool *)&self->unknown_D && M2C_FIELD(self->unknown_8, _Bool *, 5)) {
        firstContext = getPlayer();
        playerObject = player(firstContext);
        M2C_FIELD(*playerObject, void (**)(void **, s32, s32), 8)(playerObject, 1, 0);
        guide_hide();
        return 1;
    }
    if (self->unknown_10 < 2) {
        return 1;
    }
    entities_setRunningKinds(-1);
    entities_clearRunsAlways();
    secondContext = getPlayer();
    playerObject = player(secondContext);
    M2C_FIELD(*playerObject, void (**)(void **, s32, s32), 8)(playerObject, 0, 0);
    stationCamera_requestSwitch(self);
    owner = self->unknown_4;
    void *key = owner + 0xD0;
    u32 empty = 0;
    if (emptyName(M2C_FIELD(owner, u128 *, 0xd0))) {
        empty = emptyName(M2C_FIELD(owner, u128 *, 0xe0)) != 0;
    }
    u32 invert = empty ^ 1;
    /* matching device: retain the inverted flag before testing the key. */
    __asm__("" : "+r"(invert));
    if (invert) {
        item = PlaceholderTable_find(stagePlaceholders, key);
        if (item != 0) {
            Placeholder_getMatrix(sp, item);
            Matrix_construct((sp + 0x40));
            context = getPlayer();
            M2C_FIELD(*context, M2C_UNK (**)(void **, s128, void *), 0xC)(context, D_0071DDD0, (sp + 0x40));
            Matrix_construct((sp + 0x80));
            matrix = Matrix_invert((sp + 0x80), (sp + 0x40));
            Matrix_construct((sp + 0xC0));
            Matrix_multiply((sp + 0xC0), sp, matrix);
            targetContext = getPlayer();
            target = targetContext->vtable->query(targetContext, D_0071DDE0);
            target->vtable->push(target, (sp + 0xC0), -1);
        }
    }
    if (self->unknown_E != 0) {
        Octaword_fromText((sp + 0x100), &D_0071DDF0);
        sound_play((sp + 0x100));
    }
    return 0;
}
